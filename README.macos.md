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
cross-compilation utilities for `x86_64-pc-solaris2.11`.  Install it to
`/opt/bsros/toolchain/`.  The tools used from bsros are `ar`, `as`, `objcopy`,
and `objdump` — not the linker (see below).

### Cross-compiler — illumos-gcc 15.2.0

illumos requires its own GCC fork.  Build a multilib (32- and 64-bit) cross-
compiler targeting `x86_64-pc-solaris2.11`.  GCC must be configured with
`--with-ld` pointing at the Sun SGS linker built from the gate source — this
means there is a bootstrap dependency: the SGS linker must be built first.

**Step 1 — build the SGS linker** (requires `build-host-tools.sh` to have run
already — see [Building the host tools](#building-the-host-tools) below):

```bash
/usr/local/bin/ksh usr/src/tools/proto/root_i386-nd/opt/onbld/bin/bldenv \
    illumos-macos.sh "cd usr/src/tools/sgs && dmake install"
```

The SGS ld binary will be at:
`usr/src/tools/proto/root_i386-nd/opt/onbld/bin/amd64/ld`

**Step 2 — build GCC:**

```bash
git clone https://github.com/illumos/illumos-gcc.git
cd illumos-gcc
git checkout il-15_2_0

# Substitute the actual absolute path to your gate checkout:
GATE="$HOME/Projects/illumos-gate"
SGS_LD="$GATE/usr/src/tools/proto/root_i386-nd/opt/onbld/bin/amd64/ld"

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

`illumos-macos.sh` references several helper scripts and wrappers that live
under `~/.illumos-macos-tools/`:

| Path | Purpose |
|---|---|
| `bin/dmake` | Symlink to `~/Projects/sunmake/sunmake` (see above) |
| `bin/mcs` | Stub for `mcs(1)` (macOS has no equivalent; a no-op wrapper suffices) |
| `bin/cross-strip` | Wrapper for `x86_64-pc-solaris2.11-strip` from the bsros toolchain |
| `bin/dtrace` | Stub that does nothing (DTrace not available on macOS) |
| `bin/make-genassym-auto` | Wrapper for the cross-genassym build step |
| `bin/msgfmt-wrapper` | Wrapper for GNU `msgfmt -s` (see note below) |
| `java/` | Java stub directory (for `JAVA_ROOT`; can be an empty dir if Java-dependent components are disabled) |

> **`MSGFMT_Darwin` known issue:** `usr/src/Makefile.master` currently contains
> a hardcoded personal path for `MSGFMT_Darwin`:
> ```
> MSGFMT_Darwin=  /Users/andy/.illumos-macos-tools/bin/msgfmt-wrapper
> ```
> You will need to update this to match your own `msgfmt` installation before
> building.  `msgfmt` is available via `brew install gettext`; a simple wrapper
> that invokes `msgfmt -s "$@"` is sufficient.

---

## Building the host tools

Host tools are programs that run on the macOS build machine (not on illumos).
These include `ctfconvert`, `ctfmerge`, `cw` (the compiler wrapper), `rpcgen`,
`sgsmsg`, `install`, and the Sun SGS linker itself.

**Pass 1** — build the bootstrap tools (Apple Clang, no dmake required):

```bash
./build-host-tools.sh
```

This installs `cw`, `install`, CTF tools, `rpcgen`, `sgsmsg`, and `geniconvtbl`
into `usr/src/tools/proto/root_i386-nd/opt/onbld/`.

**Pass 2** — build the remaining onbld tools including the Sun SGS linker:

```bash
/usr/local/bin/ksh usr/src/tools/proto/root_i386-nd/opt/onbld/bin/bldenv \
    illumos-macos.sh "cd usr/src/tools && dmake install"
```

> **Note:** The SGS linker (`usr/src/tools/sgs/ld`) must be built before
> GCC is configured with `--with-ld` (see the cross-compiler section above).
> If you are building GCC for the first time, run pass 1 first, then
> `dmake install` in `usr/src/tools/sgs`, then build GCC, then complete
> pass 2 for the remaining tools.

---

## Build environment

The file `illumos-macos.sh` at the root of the workspace is the build
environment configuration, analogous to an illumos `nightly.sh` config.

Key variables it sets:

| Variable | Value | Purpose |
|---|---|---|
| `GNUC_ROOT` | `~/illumos-gcc-15` | illumos GCC cross-compiler |
| `ADJUNCT_PROTO` | `~/bsros-multilib-sdk` | Headers and stub libraries |
| `ONBLD_TOOLS` | `usr/src/tools/proto/root_i386-nd/opt/onbld` | Host tools (built above) |
| `DMAKE` | `~/Projects/sunmake/sunmake` | dmake binary |
| `AR` | `/opt/bsros/toolchain/.../ar` | GNU ar for ELF-compatible archives |
| `DMAKE_SHELL` | `/usr/local/bin/ksh` | ksh93 as recipe shell |
| `CW_LINKER` | (set by Makefile.master via `$(LD)`) | Directs cw to use SGS ld at link time |

---

## Building

Enter the build environment using `bldenv`:

```bash
/usr/local/bin/ksh usr/src/tools/proto/root_i386-nd/opt/onbld/bin/bldenv \
    illumos-macos.sh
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
| Host tools | Solaris binaries, built by the Makefile system | Built with Apple Clang via `build-host-tools.sh` + `dmake install` |
| `cw` compiler wrapper | Thin GCC/Sun cc wrapper | Extended with `CLANG` style for Apple Clang native builds, macOS linker flag translation, and `-_clang=` flag support |
| Bootstrap | Standard `nightly` / `bldenv` | Same, plus `build-host-tools.sh` first run |
| sischeck | Runs (Solaris nm format) | Skipped on Darwin (GNU nm has incompatible output format) |
| 32-bit support | Native `-m32` via system GCC | Requires multilib cross-compiler; Apple Clang skips `-m32` |

### In-tree source changes

The macOS port required changes across several areas of the tree:

- **`usr/src/tools/cw/cw.c`** — Added `CLANG` compiler style; macOS linker flag
  translation (`-Wl,-z*` stripping, `-shared` → `-dynamiclib`, Solaris RPATH →
  `@loader_path`); `-_clang=` flag option; UB fixes for `stderr` redirect and
  `rusage` format strings; `mktemp`/`tempnam` → `mkstemp` for macOS
- **`usr/src/tools/Makefile.tools`** — Added Darwin-specific `CPPFLAGS`
  (darwin-compat shims, UTS fallback headers); cleared `CPPFLAGS.master` to
  prevent sysroot paths leaking into native host tool builds
- **`usr/src/Makefile.native`** — Cleared `CPPFLAGS.master`, suppressed CTF
  for native (Mach-O) builds
- **`usr/src/tools/Makefile`** — Added `Darwin_BOOT_SUBDIRS` excluding `lex`
  and `yacc` (Solaris-specific source, replaced by flex/bison wrappers)
- **`usr/src/tools/install.bin/Makefile`** — Compiles `mkdirp.c` from source on
  Darwin instead of linking `-lgen` (not available on macOS)
- **`usr/src/tools/darwin-compat/`** — Compatibility shim headers for illumos
  APIs absent from macOS (endian, sysmacros, libgen, etc.)
- **`usr/src/cmd/sgs/include_darwin/`** — Compatibility headers for the SGS
  linker build on macOS
- **`usr/src/cmd/fm/eversholt/common/stats.c`** — Fixed `hrtime_t`/`gethrtime`
  conflict for macOS native builds
- Many individual `cmd/` and `lib/` Makefiles — Darwin-specific adjustments for
  lex/yacc invocation, assembly preprocessing, and tool paths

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
