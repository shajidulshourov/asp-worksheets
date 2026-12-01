# Advanced Systems Programming (UFCFWK-15-2)

My lab work and exercises for UFCFWK-15-2, written and tested on `csctcloud.uwe.ac.uk` across C, 32-bit x86 NASM assembly, and a minimal bootable kernel.

## Worksheet 0 (`ws0`)
Foundational C exercises covering pointers, reading/writing files (`foo.txt`), and a multi-file Tic-Tac-Toe game (`board.c`/`board.h`, `game.c`/`game.h`, `main.c`).

## Worksheet 1 (`ws1`) — An Echo of Assembler
32-bit x86 NASM programs linked with `driver.c` and the `asm_io` routines.

### Building and cleaning
Run `make` inside `ws1/` to build the binaries into `ws1/src/`, or `make clean` to clear out object files and executables:

```bash
cd ws1
make
make clean
