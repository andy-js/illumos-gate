# Building illumos-gate on macOS

This document describes how to build illumos-gate on macOS as a
cross-compilation host, producing valid Solaris ELF binaries for
`x86_64-pc-solaris2.11`.

The build produces output identical to a native illumos build: 32- and 64-bit
ELF binaries with the correct Solaris OS/ABI, dynamic interpreter
(`/usr/lib/amd64/ld.so.1`), and embedded CTF type information.  The binaries
are suitable for copying to an illumos system.

---

## Prerequisites

### Hardware / OS

- macOS (Intel or Apple Silicon — tested on Intel Xeon)
- Xcode Command Line Tools (`xcode-select --install`)

### Required packages

Install via Homebrew:

```bash
brew install libelf ksh gnu-tar gettext
```

- **libelf** — used by the CTF host tools (`ctfconvert`, `ctfmerge`) and the
  SGS linker build
- **ksh** — ksh93 is required as the `dmake` recipe shell for the main
  `usr/src` build; some Makefile recipes use shell syntax that macOS
  `/bin/sh` does not accept
- **gnu-tar** — for packaging (optional for a plain build)
- **gettext** — provides `msgfmt`, used when building message catalogues

### Cross-toolchain — bsros

The [bsros](https://github.com/richlowe/bsros) toolchain provides pre-built
cross-compilation utilities for `x86_64-pc-solaris2.11`.  Install it to
`/opt/bsros/toolchain/`.  The tools used from bsros are `ar`, `as`, `objcopy`,
and `objdump` — not the linker (see below).

### Cross-compiler — illumos-gcc 15.2.0

illumos requires its own GCC fork.  Build a multilib (32- and 64-bit) cross-
compiler targeting `x86_64-pc-solaris2.11`.  GCC must be configured with
`--with-ld` pointing at the Sun SGS linker built from the gate source — this
means there is a bootstrap dependency: the SGS linker must be built first.

**Step 1 — build the host tools** (which include the SGS linker):

See [Building the host tools](#building-the-host-tools) below.  The SGS ld
binary will be at:
`usr/src/tools/proto/root_i386-nd/opt/onbld/bin/amd64/ld`

**Step 2 — build GCC:**

```bash
git clone https://github.com/illumos/illumos-gcc.git
cd illumos-gcc
git checkout il-15_2_0

GATE="$HOME/Projects/illumos-gate"
SGS_LD="/opt/onbld/bin/amd64/ld"

mkdir build && cd build
../configure \
    --prefix="$HOME/illumos-gcc-15" \
    --target=x86_64-pc-solaris2.11 \
    --enable-languages=c,c++ \
    --enable-multilib \
    --with-multilib-list=m64,m32 \
    --with-sysroot="$HOME/bsros-multilib-sdk" \
    --with-ld="$SGS_LD" \
    --disable-nls \
    --disable-libgomp \
    --disable-libmudflap

make -j"$(sysctl -n hw.logicalcpu)"
make install
```

The compiler will be installed to `~/illumos-gcc-15/`.

### Sysroot — bsros-multilib-sdk

A pre-built illumos sysroot containing headers and stub libraries for both
32-bit (`/lib`, `/usr/lib`) and 64-bit (`/lib/amd64`, `/usr/lib/amd64`).
Place it at `~/bsros-multilib-sdk/`.

This is used as the GCC `--with-sysroot` and as `ADJUNCT_PROTO` in the build
environment.  Ensure the sysroot's `libc.so.1` is recent enough to contain all
symbols required by the gate (SDK version `23.9.0TEST.6364` or newer is known
to work).

### dmake — sunmake

illumos uses `dmake` (Sun's parallel make).  A compatible implementation is
available at [richlowe/sunmake](https://github.com/richlowe/sunmake):

```bash
git clone https://github.com/richlowe/sunmake.git ~/Projects/sunmake
cd ~/Projects/sunmake
make
```

The built binary is `~/Projects/sunmake/sunmake`.

`illumos-macos.sh` sets `DMAKE` to this path directly, and also sets `MAKE`
to a `dmake` symlink under `~/.illumos-macos-tools/bin/` (used by build
recipes that invoke `$(MAKE)` directly):

```bash
mkdir -p ~/.illumos-macos-tools/bin
ln -sf ~/Projects/sunmake/sunmake ~/.illumos-macos-tools/bin/dmake
```

### Helper tools — ~/.illumos-macos-tools

`illumos-macos.sh` references a small set of helper scripts and symlinks under
`~/.illumos-macos-tools/`:

| Path | Purpose |
|---|---|
| `bin/cross-strip` | Wrapper for `x86_64-pc-solaris2.11-strip` from the bsros toolchain |
| `bin/dtrace` | Stub that does nothing (DTrace not available on macOS) |
| `bin/ksh93` | Symlink to `/usr/local/bin/ksh` (Homebrew ksh) |
| `bin/nawk` | Symlink to `/usr/bin/awk` |
| `java/` | Java stub directory (for `JAVA_ROOT`; can be an empty dir if Java-dependent components are disabled) |

All other tools (`mcs`, `sgsmsg`, `geniconvtbl`, `msgfmt`, etc.) are provided
by the in-tree host tools build and are looked up via `ONBLD_TOOLS` or
explicit Makefile variables; no PATH wrappers are needed for them.

---

## Building the host tools

Host tools are programs that run on the macOS build machine (not on illumos).
They include `ctfconvert`, `ctfmerge`, `cw` (the compiler wrapper), `rpcgen`,
`sgsmsg`, `localedef`, `svccfg`, `tic`, `zic`, `install`, `dmake`, the Sun
SGS linker, and around 50 other binaries.  They are installed at `/opt/onbld`.

If a pre-built `/opt/onbld` package is available for your macOS version,
install it and skip to [Building](#building).  Otherwise build from source:

### Pass 1 — bootstrap

`cw` (the compiler wrapper) must exist before the Makefile system can compile
anything, since all C compilation goes through it.  The `build-host-tools.sh`
script builds `cw` and ~12 other frequently-needed tools directly with Apple
Clang, with no dependency on a pre-existing `cw`:

```bash
./build-host-tools.sh
```

This installs `cw`, `install`, the CTF tools, `rpcgen`, `sgsmsg`,
`geniconvtbl`, and `smatch` into
`usr/src/tools/proto/root_i386-nd/opt/onbld/`.

### Pass 2 — full build

With `cw` in place, the complete `usr/src/tools` tree can be built using the
standard Makefile system.  This requires `dmake`; for the initial bootstrap
pass you can use [sunmake](https://github.com/richlowe/sunmake) as a
dmake-compatible substitute:

```bash
ONBLD_TOOLS=$PWD/usr/src/tools/proto/root_i386-nd/opt/onbld \
MAKE=/path/to/sunmake \
/usr/local/bin/ksh $PWD/usr/src/tools/proto/root_i386-nd/opt/onbld/bin/bldenv \
    illumos-macos.sh 'cd $SRC/tools && dmake install'
```

This produces all remaining tools including the Sun SGS linker (`amd64/ld`)
and `dmake` itself.

### Installing to /opt/onbld

After pass 2, install the proto directory to `/opt/onbld`:

```bash
sudo rsync -a --delete \
    usr/src/tools/proto/root_i386-nd/opt/onbld/ \
    /opt/onbld/
```

All subsequent builds use `/opt/onbld` directly.  The SGS ld binary needed
for the GCC `--with-ld` option is at `/opt/onbld/bin/amd64/ld`.

> **Note:** If you are building GCC for the first time, complete the host
> tools build and install before running the GCC configure step.

---

## Build environment

The file `illumos-macos.sh` at the root of the workspace is the build
environment configuration, analogous to an illumos `nightly.sh` config.

Key variables it sets:

| Variable | Value | Purpose |
|---|---|---|
| `GNUC_ROOT` | `~/illumos-gcc-15` | illumos GCC cross-compiler |
| `ADJUNCT_PROTO` | `~/bsros-multilib-sdk` | Headers and stub libraries |
| `ONBLD_TOOLS` | `/opt/onbld` | Pre-installed host tools |
| `DMAKE` / `MAKE` | `/opt/onbld/bin/i386/dmake` | dmake binary (from onbld) |
| `AR` | `/opt/bsros/toolchain/.../ar` | GNU ar for ELF-compatible archives |
| `DMAKE_SHELL` | `/usr/local/bin/ksh` | ksh93 as recipe shell |
| `CW_LINKER` | (set by Makefile.master via `$(LD)`) | Directs cw to use SGS ld at link time |

---

## Building

Enter the build environment using `bldenv`:

```bash
/usr/local/bin/ksh /opt/onbld/bin/bldenv illumos-macos.sh
```

Then build individual areas:

```bash
# Just commands
cd usr/src/cmd
dmake install

# Just userspace libraries
cd usr/src/lib
dmake install

# All of usr/src/cmd + lib + head (not uts — kernel build not yet supported)
cd usr/src
dmake install
```

Output lands in `proto/root_i386/` (the proto area), mirroring the layout of
an installed illumos system.

> **Kernel build:** `usr/src/uts` is not currently supported on macOS.

---

## How the macOS build differs from a native illumos build

| Aspect | Native illumos | macOS |
|---|---|---|
| Compiler | illumos-gcc native (host = target) | illumos-gcc as cross-compiler (`x86_64-pc-solaris2.11`) |
| Sun ld | Native Solaris binary from SGS | Rebuilt from SGS source as a macOS Mach-O binary |
| Host tools | Solaris binaries, built by the Makefile system | Bootstrapped with Apple Clang via `build-host-tools.sh`, then rebuilt by `dmake install` |
| `cw` compiler wrapper | Thin GCC/Sun cc wrapper | Extended with `clang` compiler style for Apple Clang native builds; `-_clang=` and `-_gnu=` flag options; Solaris RPATH (`-Wl,-h`) → macOS `-install_name`; `-shared` → `-dynamiclib` |
| Solaris ELF linker flags | Used for all links | Cleared for native (Mach-O) host tool builds via `Makefile.native`, `Makefile.tools`, and `Makefile.targ`; used normally for cross-compiled target binaries |
| Bootstrap | Standard `nightly` / `bldenv` | Same, plus `build-host-tools.sh` first |
| sischeck | Runs (Solaris nm format) | Skipped on Darwin (GNU nm has incompatible output format) |
| 32-bit support | Native `-m32` via system GCC | Requires multilib cross-compiler; Apple Clang skips `-m32` |

### In-tree source changes

The macOS port required changes across several areas of the tree:

- **`usr/src/tools/cw/cw.c`** — Added `clang` compiler style for Apple Clang
  native builds; `-_clang=FLAG` passes FLAG only to Clang, `-_gnu=FLAG`
  passes to both GCC and Clang; Solaris RPATH translation (`-Wl,-h` →
  `-install_name,@rpath/`); `-shared` → `-dynamiclib`; UB fixes for
  `stderr` redirect and `rusage` format strings; `tempnam` → `mkstemp`
- **`usr/src/Makefile.master`** — Darwin tool path overrides (`MKDIR`, `CP`,
  `AWK`, etc.); Python version detection; `MSGFMT_Darwin` pointing at the
  in-tree `msgfmt` onbld tool; CERRWARN using `-_gnu=` where appropriate
- **`usr/src/Makefile.native`** — Defines `NATIVE_CPPFLAGS` for Darwin
  (darwin-compat headers, UTS fallback includes via `-idirafter`); clears all
  Solaris ELF linker flags (`ZTEXT`, `ZDEFS`, `BDIRECT`, `LDCHECKS`,
  `MAPFILE.*`, etc.) for native Mach-O builds; suppresses CTF operations on
  native binaries; uses `strip -x` instead of `mcs` for `POST_PROCESS`
- **`usr/src/tools/Makefile.tools`** — Darwin `CPPFLAGS` (darwin-compat shims,
  libelf prefix); cleared `CPPFLAGS.master` to prevent sysroot paths leaking
  into native host tool builds; Darwin overrides for all Solaris ELF linker
  flags; libelf prefix detection via `brew --prefix libelf`
- **`usr/src/tools/Makefile.targ`** — Clears `MAPFILES` on Darwin for all
  binary tool builds (macOS ld does not understand ELF version scripts)
- **`usr/src/tools/sgs/Makefile.com`** — Re-applies all Darwin linker flag
  overrides after `cmd/Makefile.cmd` re-reads `Makefile.master`; `.dylib`
  instead of `.so` for shared libraries; `AR` pointing at bsros GNU ar
- **`usr/src/tools/ctf/Makefile.ctf`** — Darwin overrides for CTF tool links
  (`ZTEXT`, `ZDEFS`, `MAPFILE.*`, `ZLAZYLOAD`); `-DHAVE_LIBELF_H=1` for
  libdwarf; libelf include path
- **`usr/src/tools/darwin-compat/`** — Compatibility shim headers for illumos
  APIs absent from macOS: `endian.h`, `sys/sysmacros.h`, `sys/debug.h`,
  `sys/types.h`, `sys/note.h`, `libelf.h`, `gelf.h`, and others; most use
  `#include_next` to chain to system headers
- **`usr/src/cmd/sgs/include_darwin/`** — Compatibility headers for the SGS
  linker build on macOS
- **`usr/src/tools/Makefile`** — `Darwin_BOOT_SUBDIRS` excluding `lex` and
  `yacc` (replaced by Homebrew flex/bison wrappers)
- **`usr/src/tools/install.bin/Makefile`** — Compiles `mkdirp.c` from source
  on Darwin instead of linking `-lgen` (not available on macOS)
- **`usr/src/tools/geniconvtbl/Makefile`**, **`localedef/Makefile`**,
  **`rpcgen/Makefile`**, **`tic/Makefile`**, **`ndrgen/Makefile`**,
  **`protocmp/Makefile`**, **`protolist/Makefile`**,
  **`make/bin/Makefile`**, **`make/lib/mksh/Makefile`**,
  **`make/lib/vroot/Makefile`**, **`sgs/ld/Makefile`**,
  **`sgs/libld/Makefile`**, **`svc/libsqlite/Makefile`** — Clang-specific
  warning suppressors (`-_clang=`) and Darwin MAPFILES clears
- **`usr/src/cmd/fm/eversholt/common/stats.c`** — Fixed `hrtime_t`/`gethrtime`
  conflict for macOS native builds
- Many individual `cmd/` and `lib/` Makefiles — Darwin-specific adjustments
  for lex/yacc invocation, assembly preprocessing, and tool paths

---

## Notes

- **Sun ld vs GNU ld:** The Sun SGS linker handles all Solaris-specific linker
  flags (`-Bdirect`, `-zassert-deflib`, `-ztype=kmod`, etc.) natively.  It is
  invoked for all cross-compilation (target) links via `LD_ALTEXEC`.  Apple's
  system linker (`ld`) is used only for macOS-native host tool builds.
  The bsros toolchain contributes `ar`, `as`, `objcopy`, and `objdump` for
  cross-compilation; its GNU ld is not used.
- **CTF data:** `ctfconvert` and `ctfmerge` run as native macOS binaries and
  embed CTF type information into the Solaris ELF output correctly.
- **Python and Perl modules:** Disabled in `illumos-macos.sh`
  (`BUILDPY2`, `BUILDPERL32`, etc.) as cross-building them is complex and
  not required for the core OS components.
