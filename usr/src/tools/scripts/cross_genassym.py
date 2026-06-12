#!/usr/bin/env python3
"""
cross_genassym.py: Extract genassym output by cross-compiling genassym.c
to assembly and parsing the printf argument constants.

Usage: cross_genassym.py <cross_gcc> <arch> <genassym.c> [flags...]
Output: the same text that ./genassym would print
"""
import sys, subprocess, re, os, tempfile

def main():
    if len(sys.argv) < 4:
        print("usage: cross_genassym.py <cc> <arch> <genassym.c> [flags...]",
              file=sys.stderr)
        sys.exit(1)

    cc = sys.argv[1]
    arch = sys.argv[2]
    src = sys.argv[3]
    extra_args = sys.argv[4:]

    arch_flag = "-m32" if arch == "i386" else "-m64"

    with tempfile.NamedTemporaryFile(suffix=".s", delete=False, mode='w') as f:
        asm_file = f.name

    cmd = [cc, arch_flag, "-O1", "-S", "-o", asm_file] + extra_args + [src]
    result = subprocess.run(cmd, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"cross_genassym: compiler error:\n{result.stderr}", file=sys.stderr)
        sys.exit(1)

    with open(asm_file) as f:
        asm = f.read()
    os.unlink(asm_file)

    # Parse all LC string labels and their values
    strings = {}
    for m in re.finditer(r'^(\.LC\d+):\s*\n\t\.string\t"(.*)"', asm, re.MULTILINE):
        label = m.group(1)
        val = m.group(2)
        # Unescape common escape sequences
        val = val.replace('\\t', '\t').replace('\\n', '').replace('\\"', '"')
        strings[label] = val

    # Parse the instruction sequence to find (value, format_label) pairs
    # Each printf call: push value, push $LC_label, call printf
    # Each puts call: mov/push $LC_label, call puts (no value arg)
    
    lines = asm.split('\n')
    results = []
    i = 0
    while i < len(lines):
        line = lines[i].strip()
        
        if re.search(r'\bcall\b.*\bprintf\b', line):
            # Look backwards for the two most recent push/mov arguments
            # Format: push $LC_label immediately before call
            #         push $value before that
            lc_label = None
            value = None
            j = i - 1
            while j >= max(0, i-10):
                l = lines[j].strip()
                # LC label push (format string) - usually the last push before call
                m = re.search(r'(?:pushl|movl)\s+\$(\.(LC\d+))', l)
                if m and lc_label is None:
                    lc_label = m.group(1)
                    j -= 1
                    continue
                # Value push (integer constant)
                m = re.search(r'(?:pushl|movl)\s+\$(-?\d+)', l)
                if m and value is None and lc_label is not None:
                    value = int(m.group(1))
                    break
                j -= 1
            
            if lc_label and value is not None:
                fmt = strings.get(lc_label, '')
                name_m = re.match(r'#define\s+(\w+)', fmt)
                if name_m:
                    name = name_m.group(1)
                    if value < 0:
                        value = value & 0xFFFFFFFF
                    results.append((name, value, fmt))
        
        elif re.search(r'\bcall\b.*\bputs\b', line):
            # puts takes a single string arg (the LC label)
            j = i - 1
            while j >= max(0, i-5):
                l = lines[j].strip()
                m = re.search(r'(?:pushl|movl)\s+\$(\.(LC\d+))', l)
                if m:
                    lc_label = m.group(1)
                    line_val = strings.get(lc_label, '')
                    if line_val.startswith('#define'):
                        print(line_val)
                    break
                j -= 1
        
        i += 1
    
    for name, value, fmt in results:
        print(f"#define\t{name}\t0x{value:x}")

if __name__ == '__main__':
    main()
