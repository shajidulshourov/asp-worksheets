# Advanced Systems Programming (UFCFWK-15-2)

**Module:** Advanced Systems Programming (`UFCFWK-15-2`)  
**Institution:** University of the West of England (UWE Bristol)  
**Environment:** `csctcloud.uwe.ac.uk` (GCC, NASM, GNU Make, GRUB Legacy, QEMU)  
**Authorship:** Individual work (`UFCFWK-15-2`, `csctcloud.uwe.ac.uk`)

This repository contains my individual coursework portfolio for **Advanced Systems Programming (UFCFWK-15-2)**. Across three progressive worksheets, the work moves from low-level C memory and modular program design (`ws0`) to 32-bit x86 NASM assembly (`ws1`), and culminates in building a bootable 32-bit x86 operating system kernel with a VGA framebuffer driver, hardware interrupt handling, and an interactive shell (`ws2`).

---

## Repository Overview

| Directory | Focus Area | Key Technologies |
| :--- | :--- | :--- |
| `ws0/` | C Foundations, Pointers, File I/O & Modular Game Design | C, GCC, Header/Source Separation |
| `ws1/` | 32-Bit x86 Assembly, Control Flow & Array Processing | NASM (x86), `asm_io`, C Driver, GNU Make |
| `ws2/` | Bootable Kernel, VGA Framebuffer, PIC/IDT & Interactive Shell | NASM, Freestanding C, Linker Scripts, GRUB, QEMU |

---

## Worksheet 0 (`ws0`) — C Foundations

Worksheet 0 establishes core C programming practices required before moving to bare-metal development:

- **Pointers & Memory Access:** Working directly with memory addresses, pointer dereferencing, and passing variables by reference across functions.
- **File Input/Output:** Reading from and writing to persistent text files (`foo.txt`) using standard C file streams (`fopen`, `fgets`/`fprintf`, `fclose`) with proper error checks.
- **Modular Multi-File Program (`Tic-Tac-Toe`):** A terminal-based Tic-Tac-Toe game structured cleanly across separate interface and implementation files (`board.h`/`board.c`, `game.h`/`game.c`, and `main.c`) to enforce separation of concerns and clean compilation.

---

## Worksheet 1 (`ws1`) — An Echo of Assembler

Worksheet 1 implements 32-bit x86 assembly programs in NASM linked against `driver.c` and the `asm_io` I/O routines.

### Build and Clean Instructions
All targets are managed via `ws1/Makefile`:

```bash
cd ws1
make        # Assemble and link all binaries into ws1/src/
make clean  # Remove generated object files and executables
