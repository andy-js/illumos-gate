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
brew install libelf ksh gnu-tar
```

- **libelf** — used by the CTF host tools (`ctfconvert`, `ctfmerge`)
- **ksh** — ksh93 is used as the `dmake` recipe shell (macOS `/bin/sh` rejects
  some illumos Makefile patterns)
- **gnu-tar** — for packaging (optional for a plain build)

### Cross-toolchain — bsros

The [bsros](https://github.com/richlowe/bsros) toolchain provides pre-built
binutils for `x86_64-pc-solaris2.11`.  Install it to `/opt/bsros/toolchain/`.
It provides `ar`, `as`, `objcopy`, and `objdump`.

> **Note:** The linker bundled with bsros is GNU ld and is **not used** for
> Solaris ELF target builds.  The Sun SGS linker (built in-tree) is used
> instead.

### Cross-compiler — illumos-gcc 15.2.0

illumos requires its own GCC fork.  Build a multilib (32- and 64-bit) cross-
compiler targeting `x86_64-pc-solaris2.11`:

```bash
git clone https://github.com/illumos/illumos-gcc.git
cd illumos-gcc
git checkout il-15_2_0

mkdir build && cd build
../configure \
    --prefix="$HOME/illumos-gcc-15" \
    --target=x86_64-pc-solaris2.11 \
    --enable-languages=c,c++ \
    --enable-multilib \
    --with-multilib-list=m64,m32 \
    --with-sysroot="$HOME/bsros-multilib-sdk" \
    --with-ld="$HOME/illumos-macos-tools/bin/amd64/ld"  # set after host tools are built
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
environment.

### dmake — sunmake

illumos uses `dmake` (Sun's parallel make).  A compatible implementation is
available at [richlowe/sunmake](https://github.com/richlowe/sunmake):

```bash
git clone https://github.com/richlowe/sunmake.git ~/Projects/sunmake
cd ~/Projects/sunmake
make
```

The built binary is `~/Projects/sunmake/sunmake`.

A `dmake` symlink must be in `PATH`:

```bash
mkdir -p ~/.illumos-macos-tools/bin
ln -sf ~/Projects/sunmake/sunmake ~/.illumos-macos-tools/bin/dmake
```

---

## Building the host tools

Host tools are programs that run on the macOS build machine (not on illumos).
These include `ctfconvert`, `ctfmerge`, `cw` (the compiler wrapper), `rpcgen`,
`sgsmsg`, `install`, and the Sun SGS linker itself.

From the root of the illumos-gate checkout:

```bash
./build-host-tools.sh
```

This script uses Apple Clang to build the host tools and installs them into
`usr/src/tools/proto/root_i386-nd/opt/onbld/`.

The Sun SGS linker is built as part of this step via:

```bash
bldenv illumos-macos.sh "cd usr/src/tools/sgs/ld && dmake install"
```

After both the host tools and the SGS linker are built, the compiler should be
reconfigured (or rebuilt) with `--with-ld` pointing at the installed
`amd64/ld`.

---

## Build environment

The file `illumos-macos.sh` at the root of the workspace is the build
environment configuration, analogous to an illumos `nightly.sh` config.

Key variables it sets:

| Variable | Value | Purpose |
|---|---|---|
| `GNUC_ROOT` | `~/illumos-gcc-15` | illumos GCC cross-compiler |
| `ADJUNCT_PROTO` | `~/bsros-multilib-sdk` | Headers and stub libraries |
| `ONBLD_TOOLS` | `usr/src/tools/proto/root_i386-nd/opt/onbld` | Host tools (built by `build-host-tools.sh`) |
| `DMAKE` | `~/Projects/sunmake/sunmake` | dmake binary |
| `AR` | `/opt/bsros/toolchain/.../ar` | GNU ar for ELF-compatible archives |
| `DMAKE_SHELL` | `/usr/local/bin/ksh` | ksh93 as recipe shell |

---

## Building

Enter the build environment using `bldenv`:

```bash
bldenv illumos-macos.sh
```

Then build individual areas:

```bash
# All of usr/src (cmd + lib + head + uts)
cd usr/src
dmake -j34 install

# Just the kernel
cd usr/src/uts
dmake -j34 install

# Just userspace libraries
cd usr/src/lib
dmake -j34 install

# Just commands
cd usr/src/cmd
dmake -j34 install
```

Output lands in `proto/root_i386/` (the proto area), mirroring the layout of
an installed illumos system.

---

## How the macOS build differs from a native illumos build

| Aspect | Native illumos | macOS |
|---|---|---|
| Compiler | illumos-gcc native (host = target) | illumos-gcc as cross-compiler (`x86_64-pc-solaris2.11`) |
| Sun ld | Native Solaris binary from SGS | Rebuilt from SGS source as a macOS Mach-O binary |
| Host tools | Solaris binaries, built in the gate | Built with Apple Clang via `build-host-tools.sh` |
| Bootstrap | Standard `nightly` / `bldenv` | Same, plus `build-host-tools.sh` first run |
| sischeck | Runs (Solaris nm format) | Skipped on Darwin (GNU nm has incompatible output format) |

The Makefile source changes required are minimal:
- `usr/src/uts/Makefile.targ` — skip `sischeck` on Darwin
- `usr/src/uts/intel/audioemu10k/Makefile` — fix bare `-D` flag incompatible with Clang

---

## Notes

- **32-bit support:** The cross-compiler must be built with `--enable-multilib`
  to produce 32-bit (`-m32`) Solaris ELF binaries alongside 64-bit ones.
- **Sun ld vs GNU ld:** The Sun SGS linker handles all Solaris-specific linker
  flags (`-Bdirect`, `-zassert-deflib`, `-ztype=kmod`, etc.) natively.  The
  bsros GNU ld is only used for macOS-native host tool builds where it is the
  host toolchain linker.
- **CTF data:** `ctfconvert` and `ctfmerge` run as native macOS binaries and
  embed CTF type information into the Solaris ELF output correctly.
- **Python and Perl modules:** Disabled in `illumos-macos.sh`
  (`BUILDPY2`, `BUILDPERL32`, etc.) as cross-building them is complex and
  not required for the core OS components.
