# Worksheet 2 — Bootable Kernel, Framebuffer & Interrupts

In this worksheet, I built a small 32-bit x86 kernel from scratch, booted it via GRUB Legacy in QEMU, added text output and a hardware cursor on the VGA screen, and wired up keyboard interrupts for a basic interactive shell.

## Project Layout
- `source/loader.asm` — Holds the Multiboot header (`0x1BADB002`), sets up a 4 KB stack in `.bss`, and calls `kmain`.
- `source/link.ld` — Places the kernel at `0x00100000` with `0x1000` section alignment.
- `source/kmain.c` — Main C entry point, helper functions, and the interactive shell.
- `source/interrupts.asm` — Loads the IDT (`lidt`) and wraps the IRQ1 keyboard interrupt handler.
- `drivers/fb.h`, `drivers/fb.c` — Writes characters and attributes to the 80x25 VGA text buffer (`0x000B8000`) and moves the hardware cursor via ports `0x3D4` and `0x3D5`.
- `drivers/keyboard.h`, `drivers/keyboard.c` — Sets up the 256-entry IDT, remaps the 8259 PIC, and handles PS/2 keyboard input on IRQ1.
- `iso/boot/grub/menu.lst` — GRUB Legacy configuration loading `/boot/kernel.elf`.
- `Makefile` — Builds the kernel, packages the bootable ISO, and runs QEMU.

## What I Built

### Part 1: Booting, Calling C, and Screen Output
1. **Bootable ISO & `0xCAFEBABE`:** Placing the Multiboot header at the start of `.text` allows GRUB Legacy to load `kernel.elf` at `0x00100000`, set `eax` to `0xCAFEBABE`, and enter a safe spin loop once done.
2. **Jumping into C:** `loader.asm` sets up a 4 KB stack (`esp`) and calls `kmain` in C, alongside helper functions (`sum_of_three`, `max_of_two`, `clamp_range`).
3. **Framebuffer & Cursor:** Instead of relying on standard C `printf`, `fb.c` writes `(character, attribute)` pairs directly into memory at `0x000B8000` and updates the blinking cursor via ports `0x3D4` and `0x3D5`. Running `make run-curses` picks a per-user telnet monitor port so multiple users on `csctcloud.uwe.ac.uk` do not collide.

### Part 2: IDT, 8259 PIC, Keyboard IRQ1 & Basic Shell
- Remaps PIC1 to vectors `0x20..0x27` and PIC2 to `0x28..0x2F`.
- Installs a 256-entry IDT and routes IRQ1 (vector `0x21`) through `irq1_stub` to read scancodes from port `0x60` and send the end-of-interrupt signal (`0x20`) back to port `0x20`.
- Provides an interactive framebuffer shell supporting `help`, `clear`, `echo <text>`, `about`, and basic math.

![Interactive shell running in QEMU](screenshots/shel.png)

## Collaboration & Authorship
Completed individually on `csctcloud.uwe.ac.uk` for UFCFWK-15-2, with no collaboration with other students.

## References
- *The Little Book about OS Development* (module text).
- OSDev Wiki (`https://wiki.osdev.org/`) and UFCFWK-15-2 lecture/worksheet materials.
