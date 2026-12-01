# Advanced Systems Programming (UFCFWK-15-2) Worksheets

## Worksheet 0 (`ws0`)
- C fundamentals, pointers, file I/O (`foo.txt`), and multi-file TicTacToe (`board.c`/`board.h`, `game.c`/`game.h`, `main.c`).

## Worksheet 1 (`ws1`)
x86 NASM assembly programs linked with `driver.c` and `asm_io` (`asm_io.inc` / `asm_io.asm`).

### Build Instructions
From `ws1/`:
- `make` — build all targets in `src/`
- `make clean` — remove built object files and binaries in `src/`

### Programs in `ws1/src`
- `task1`: Basic assembly arithmetic (`15 + 6` -> `21`).
- `task1_2`: Interactive integer input program using `asm_io`.
- `task2_1`: Reads a name and count, validates `50 < count < 100`, and prints the welcome message or an error.
- `task2_2`: Initializes a 100-element array (`1..100`) and prints the total sum (`5050`).
- `task2_3`: Initializes a 100-element array (`1..100`), validates a user-entered range (`1..100`), and prints the range sum or an error.
