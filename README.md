# Steg1ano - LSB Steganography in PGM Images

Disclaimer: this is a 1st-year (S1) engineering school project, published as an authentic learning project and lightly hardened for portfolio use.

## What This Codebase Does

`steg1ano` is a C CLI tool that hides any file into a grayscale PGM image by replacing least-significant bits (LSB) of pixels, then reconstructs the file from the stego image.

At encode time, it stores three blocks in the image:

- a header (`canary`, filename length, content length),
- the original filename,
- the raw file bytes.

At decode time, it first detects whether hidden data is present (using the canary), then restores the original file.

## The Assignment

This project implements a command-line tool that hides and extracts a file inside a grayscale PGM image using least significant bit (LSB) substitution.

Based on the original assignment, the tool must:

- encode three blocks into image pixels: header, payload filename, payload bytes,
- decode without user-supplied filename by reading metadata from the embedded header,
- detect whether hidden data exists using a canary value in the header,
- support bit depth values 1, 2, 4, or 8 for LSB embedding.

Core commands:

- encode: hide a file in a cover image and write a stego image,
- decode: extract the hidden file from a stego image.

## Tech Stack

- Language: C (C99-style project layout)
- Build system: Makefile
- Tooling used in project workflow: gdb, valgrind, address/UB sanitizers
- Testing: C test executables under test/

## Repository Structure

- include/steg1ano/: module contracts (.h)
- src/: module implementations (.c)
- project/steg1ano.c: CLI entry point
- test/: provided tests
- Makefile and Makefile.inc: build and test automation

## How To Run Locally

### Prerequisites

Required tools:

- `GNU Make` 4.x
- C compiler with C99 support (`gcc` >= 10 or `clang` >= 12 recommended)

Optional (debugging/memory checks):

- `gdb` >= 10
- `valgrind` >= 3.18

### Linux (Ubuntu/Debian)

Install:

1. `sudo apt update`
2. `sudo apt install -y build-essential make clang gdb valgrind`

### Windows

Use one of these environments (recommended):

1. WSL (Ubuntu): follow Linux instructions inside WSL shell.
2. MSYS2 UCRT64 shell: install `make`, `gcc` or `clang`, then run commands there.

Alternative (native PowerShell via `winget`):

1. `winget install -e --id BrechtSanders.WinLibs.MCF.UCRT`
2. `winget install -e --id GnuWin32.Make`
3. Restart terminal so PATH updates are applied.
4. If `make` is still not found, use explicit binaries:

	- `C:/Users/<you>/AppData/Local/Microsoft/WinGet/Packages/BrechtSanders.WinLibs.MCF.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe/mingw64/bin/mingw32-make.exe`
	- `C:/Users/<you>/AppData/Local/Microsoft/WinGet/Packages/BrechtSanders.WinLibs.MCF.UCRT_Microsoft.Winget.Source_8wekyb3d8bbwe/mingw64/bin/gcc.exe`

5. For targets using shell loops (`tests@check`), set a POSIX shell path first in PowerShell:

	- `$env:SHELL='C:/Program Files/Git/bin/sh.exe'`

Important: running `make` from plain PowerShell/CMD will fail unless GNU Make is installed and available in `PATH`.

### Build

1. `make`

### Run encode

1. `project/steg1ano encode input.pgm secret.bin output-stego.pgm -b=2`

### Run decode

1. `project/steg1ano decode output-stego.pgm`

### Run tests

1. All tests: `make tests@check`
2. Single test: `make test/lvl-1-byte_get@check`

Note: this repository includes required PGM fixtures under `image/`, so tests can run directly after build.

## About Virtual Environments

For this C project, a Python-style virtual environment is not needed.

Useful alternatives for reproducibility are:

- WSL distribution setup,
- MSYS2 environment,
- or a containerized toolchain.

The Makefile and source code do not require Python dependencies.


