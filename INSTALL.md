# Instructions

These instructions explain how to set up the tools required to build **pokeruby**.
Ruby and Sapphire use the same checkout, including German and Debug builds.
For matching ROMs, install the host tools and ARM binutils first, then build
and install agbcc. The [README](README.md) lists the supported ROMs and checksums.

## Windows

### Windows 10/11 (WSL)

Open an Ubuntu terminal and follow the [Debian/Ubuntu instructions](#debianubuntu-based-distributions).
Keep both repositories in the Linux filesystem, for example under `~/decomps`.
Run all build commands in the same environment.

### Windows (MSYS2 or Cygwin)

Install devkitARM with the GBA development tools. In your chosen shell, install
Git, GNU Make, GCC, G++, pkg-config, and the development headers and libraries
for libpng and zlib. Check that `arm-none-eabi-as` and `arm-none-eabi-ld`
are on your PATH. Continue with [Installation](#installation).

<details>
<summary>Switching terminals</summary>

Host executables built for one environment may not run in another.
Rebuild agbcc in the new environment and reinstall it into pokeruby.
Run `make clean-tools` in pokeruby before the next build.
</details>

## macOS

Install the Xcode Command Line Tools and devkitARM. The Makefile uses
`arm-none-eabi-cpp` on macOS. With Homebrew, install the host dependencies:

```bash
brew install git make libpng pkg-config
```

Use `gmake` for GNU Make if necessary. Continue with [Installation](#installation).

## Linux

### Debian/Ubuntu-based distributions

```bash
sudo apt update
sudo apt install build-essential binutils-arm-none-eabi git libpng-dev pkg-config
```

### Arch Linux

```bash
sudo pacman -S base-devel arm-none-eabi-binutils arm-none-eabi-newlib git libpng pkgconf
```

### NixOS

```bash
nix-shell -p pkgsCross.arm-embedded.stdenv.cc git pkg-config libpng
```

### Other distributions

Install Bash, Git, GNU Make, GCC, G++, ARM binutils (`arm-none-eabi-`),
pkg-config, libpng and zlib development files, and `sha1sum` or `shasum`.
On OpenBSD use `gmake` instead of `make`.

## Installation

1. Start in the directory containing your pokeruby checkout. If you already
   have this branch, keep it. To clone this branch, run:

   ```bash
   git clone -b sync-name-from-pokeemerald-2 https://github.com/Wokann/pokeruby.git
   ```

2. Install agbcc into pokeruby. If you do not already have agbcc, run:

   ```bash
   git clone https://github.com/pret/agbcc
   cd agbcc
   ./build.sh
   ./install.sh ../pokeruby
   cd ..
   ```

   If you already built agbcc in the same environment, run only the install
   step from the agbcc directory. The compiler is installed in
   `pokeruby/tools/agbcc`. It is not a Git submodule.

## Build pokeruby

```bash
cd pokeruby
make
```

The default build produces **pokeruby.gba** (English Ruby 1.0).
Make builds the host tools and generates the required data automatically.
To build a specific ROM, pass one target from the table to `make`.

| Language | Release | Ruby | Sapphire |
| --- | --- | --- | --- |
| English | 1.0 | `ruby` | `sapphire` |
| English | 1.1 | `ruby_rev1` | `sapphire_rev1` |
| English | 1.2 | `ruby_rev2` | `sapphire_rev2` |
| English | Debug | `ruby_debug` | `sapphire_debug` |
| German | 1.0 | `ruby_de` | `sapphire_de` |
| German | 1.1 | `ruby_de_rev1` | `sapphire_de_rev1` |
| German | Debug | `ruby_de_debug` | `sapphire_de_debug` |

For example, to build German Sapphire 1.1, run:

```bash
make sapphire_de_rev1
```

You can switch directly between English and German targets. No Git operations
or language setup scripts are required. Build one configuration at a time
because the targets share some generated files.

# Building guidance

## Parallel builds

```bash
make -j$(nproc) ruby
```

On macOS, use `sysctl -n hw.ncpu` instead of `nproc`.

## Compare ROM to the original

```bash
make compare
```

A matching default build ends with:

```text
pokeruby.gba: OK
```

Prefix any target in the table with `compare_` to build and verify that ROM
in one step. For example:

```bash
make -j16 compare_sapphire_de_rev1
```

To verify all 14 matching ROMs, run `make -j16 compare_all` or
`./compare.sh -j16`. The configurations run in sequence and each build can
use parallel jobs. The first failure stops the check.

## Keeping intermediate files

The default C build pipes each stage into the next. To keep the preprocessed
C and assembly files for inspection, run:

```bash
make clean
make -j16 KEEP_TEMPS=1 compare_ruby
```

For example, the intermediate files for `src/main.c` are
`build/ruby/src/main.i` and `build/ruby/src/main.s`.

## Building without dependency scanning

Use `make NODEP=1` only when changes are confined to existing C or assembly
sources. Changes to headers, included files and assets may be missed.

## devkitARM's C compiler

With devkitARM installed, run `make modern` to build with
`arm-none-eabi-gcc`. This build is not intended to match the original ROM.

### Other toolchains

To use another toolchain, point `TOOLCHAIN` at the directory containing
its `bin` subdirectory:

```bash
make TOOLCHAIN="/path/to/toolchain/here"
```

For the modern build the toolchain also needs `lib`, `include` and
`arm-none-eabi` subdirectories.

### Debug information

The default agbcc build includes debug information in **pokeruby.elf**.
The `_debug` targets select the debug versions of the games, each with
its own ROM checksum.

To use the additional Debug menu translations, run:

```bash
make -j16 DEBUG_FIX=1 ruby_debug
```

This produces `pokeruby_debug_fixed.gba`. The option selects Debug mode
and uses a separate build directory. These modified ROMs have no reference
checksum. Omit `DEBUG_FIX=1` when running a comparison.

### Nonmatching code

To compile the alternative C implementations, run `make -j16 NONMATCHING=1 ruby`.
This writes to `build/ruby_nonmatching/` and produces `pokeruby_nonmatching.gba`.
Omit `NONMATCHING=1` to return to the matching build without cleaning.
