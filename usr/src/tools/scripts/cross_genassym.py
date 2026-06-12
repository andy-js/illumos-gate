#!/usr/bin/env python3
"""
cross_genassym.py: Extract genassym output by cross-compiling genassym.c
to assembly and parsing the printf/puts argument constants.

Usage: cross_genassym.py <cross_gcc> <arch> <genassym.c> [flags...] [-o output]

  <cross_gcc>  Path to the cross-compiler (e.g. x86_64-pc-solaris2.11-gcc)
  <arch>       Target architecture: i386 or amd64
  <genassym.c> Source file to cross-compile
  [flags...]   Additional compiler flags (e.g. -I paths)
  -o output    Write output as an executable shell script to this path.
               If omitted, #define lines are written to stdout.

Output: the same text that ./genassym would print when executed natively.

This script cross-compiles genassym.c to assembly and parses the integer
constants from printf/puts calls, avoiding the need to compile and run a
native binary on the build host.  It handles both:
  - i386: stack-based calling convention (pushl $value; pushl $.LC)
  - amd64: register-based calling convention (movl $value, %esi; movl $.LC, %edi)
"""
import sys, subprocess, re, os, stat, tempfile


def collect_strings(lines):
    """Return a dict mapping .LC label names to their .string values."""
    strings = {}
    current_lc = None
    for line in lines:
        lc_m = re.match(r'^(\.LC\d+):$', line.strip())
        if lc_m:
            current_lc = lc_m.group(1)
            continue
        str_m = re.match(r'^\s*\.string\s+"(.*)"', line)
        if str_m and current_lc is not None:
            val = str_m.group(1)
            val = (val.replace('\\t', '\t')
                      .replace('\\n', '')
                      .replace('\\"', '"')
                      .replace('\\\\', '\\'))
            strings[current_lc] = val
            current_lc = None
            continue
        # Only reset the current label on lines that are not assembler
        # directives (sections, alignment, CFI annotations, etc.).
        if current_lc is not None:
            stripped = line.strip()
            if stripped and not stripped.startswith('.'):
                current_lc = None
    return strings


def parse_defines_amd64(lines, strings):
    """
    Parse the amd64 register-based calling convention.
    printf(format, value): movl $value, %esi; movl $.LC, %edi; call printf
    puts(str):             movl $.LC, %edi;                     call puts
    """
    results = []
    for i, line in enumerate(lines):
        stripped = line.strip()
        if re.search(r'\bcall\b.*\bprintf\b', stripped):
            lc = value = None
            for j in range(i - 1, max(-1, i - 10), -1):
                l = lines[j].strip()
                if lc is None:
                    m = re.match(r'mov[lq]\s+\$(\.(LC\d+)),\s*%[er]di', l)
                    if m:
                        lc = m.group(1)
                        continue
                if value is None and lc is not None:
                    m = re.match(r'mov[lq]\s+\$(-?\d+),\s*%[er]si', l)
                    if m:
                        value = int(m.group(1))
                        break
            if lc and value is not None:
                fmt = strings.get(lc, '')
                nm = re.match(r'#define\s+(\w+)', fmt)
                if nm:
                    if value < 0:
                        value &= 0xFFFFFFFF
                    results.append(f"#define\t{nm.group(1)}\t0x{value:x}")
        elif re.search(r'\bcall\b.*\bputs\b', stripped):
            for j in range(i - 1, max(-1, i - 5), -1):
                l = lines[j].strip()
                m = re.match(r'mov[lq]\s+\$(\.(LC\d+)),\s*%[er]di', l)
                if m:
                    val = strings.get(m.group(1), '')
                    if val.startswith('#define'):
                        results.append(val)
                    break
    return results


def parse_defines_i386(lines, strings):
    """
    Parse the i386 stack-based calling convention.
    printf(format, value): pushl $value; pushl $.LC; call printf
    puts(str):             pushl $.LC  (or movl $.LC, (%esp));  call puts
    """
    results = []
    for i, line in enumerate(lines):
        stripped = line.strip()
        if re.search(r'\bcall\b.*\bprintf\b', stripped):
            lc = value = None
            for j in range(i - 1, max(-1, i - 10), -1):
                l = lines[j].strip()
                if lc is None:
                    m = re.match(r'pushl\s+\$(\.(LC\d+))', l)
                    if m:
                        lc = m.group(1)
                        continue
                if value is None and lc is not None:
                    m = re.match(r'pushl\s+\$(-?\d+)', l)
                    if m:
                        value = int(m.group(1))
                        break
            if lc and value is not None:
                fmt = strings.get(lc, '')
                nm = re.match(r'#define\s+(\w+)', fmt)
                if nm:
                    if value < 0:
                        value &= 0xFFFFFFFF
                    results.append(f"#define\t{nm.group(1)}\t0x{value:x}")
        elif re.search(r'\bcall\b.*\bputs\b', stripped):
            for j in range(i - 1, max(-1, i - 5), -1):
                l = lines[j].strip()
                m = re.match(r'(?:pushl|movl)\s+\$(\.(LC\d+))', l)
                if m:
                    val = strings.get(m.group(1), '')
                    if val.startswith('#define'):
                        results.append(val)
                    break
    return results


def main():
    if len(sys.argv) < 4:
        print("usage: cross_genassym.py <cc> <arch> <genassym.c> "
              "[flags...] [-o output]", file=sys.stderr)
        sys.exit(1)

    cc = sys.argv[1]
    arch = sys.argv[2]

    # Separate -o <output> from the remaining args; find the .c source file.
    rest = sys.argv[3:]
    output = None
    src = None
    extra_args = []
    i = 0
    while i < len(rest):
        if rest[i] == '-o' and i + 1 < len(rest):
            output = rest[i + 1]
            i += 2
        elif rest[i].endswith('.c'):
            src = rest[i]
            i += 1
        else:
            extra_args.append(rest[i])
            i += 1

    if src is None:
        print("cross_genassym: no .c source file found in arguments",
              file=sys.stderr)
        sys.exit(1)

    arch_flag = "-m32" if arch == "i386" else "-m64"

    with tempfile.NamedTemporaryFile(suffix=".s", delete=False) as f:
        asm_file = f.name

    try:
        cmd = [cc, arch_flag, "-O1", "-S", "-o", asm_file] + extra_args + [src]
        result = subprocess.run(cmd, capture_output=True, text=True)
        if result.returncode != 0:
            print(f"cross_genassym: compiler error:\n{result.stderr}",
                  file=sys.stderr)
            sys.exit(1)

        with open(asm_file) as f:
            asm = f.read()
    finally:
        os.unlink(asm_file)

    lines = asm.split('\n')
    strings = collect_strings(lines)

    if arch == "i386":
        defines = parse_defines_i386(lines, strings)
    else:
        defines = parse_defines_amd64(lines, strings)

    if not defines:
        print("cross_genassym: no #define lines extracted from assembly",
              file=sys.stderr)
        sys.exit(1)

    if output is None:
        for d in defines:
            print(d)
    else:
        # Write an executable shell script that prints the defines,
        # matching the output of a natively-compiled genassym binary.
        with open(output, 'w') as f:
            f.write("#!/bin/sh\n")
            for d in defines:
                # Use printf with \t literal to match the native output exactly.
                escaped = d.replace("'", "'\\''")
                f.write(f"printf '%s\\n' '{escaped}'\n")
        os.chmod(output, os.stat(output).st_mode | stat.S_IXUSR |
                 stat.S_IXGRP | stat.S_IXOTH)


if __name__ == '__main__':
    main()
