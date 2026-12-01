# Advanced Systems Programming (UFCFWK-15-2)

Lab worksheets and exercises for UFCFWK-15-2, tested on `csctcloud.uwe.ac.uk`.

## Worksheet 0 (`ws0`)
C exercises covering pointers, file handling (`foo.txt`), and a multi-file Tic-Tac-Toe program (`board.c`/`board.h`, `game.c`/`game.h`, `main.c`).

## Worksheet 1 (`ws1`)
32-bit x86 NASM assembly programs linked with `driver.c` and the `asm_io` routines.

### Building and cleaning
Run `make` inside `ws1/` to build everything into `ws1/src/`, or `make clean` to remove object files and compiled binaries:

    cd ws1
    make
    make clean

### What is in `ws1/src`
- `task1.asm`: Basic addition example (`15 + 6`, prints `21`).
- `task1_2.asm`: Interactive input example using `asm_io`.
- `task2_1.asm`: Asks for a name and repeat count, checks that the count is strictly between `50` and `100`, and prints the welcome message (or an error if out of range).
- `task2_2.asm`: Fills a 100-element array with `1` to `100` and prints the total (`5050`).
- `task2_3.asm`: Fills a 100-element array (`1` to `100`), validates a user-entered start and end range (`1` to `100`, `start <= end`), and prints the sum or an error message.
