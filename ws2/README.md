# Worksheet 2 — Bootable Kernel, Framebuffer & Interrupts

In this worksheet, I built a small 32-bit x86 kernel from scratch, got it booting in GRUB/QEMU, added text output and a hardware cursor on the VGA screen, and wired up keyboard interrupts so I could type into a basic shell.

## Project Layout

- `source/loader.asm` — Holds the Multiboot header (`0x1BADB002`), sets up a 4 KB stack in `.bss`, and jumps into `kmain`.
- `source/link.ld` — Tells the linker to place the kernel at `0x00100000` with `0x1000` section alignment.
- `source/kmain.c` — Main C entry point, helper functions, and the interactive shell.
- `source/interrupts.asm` — Loads the IDT (`lidt`) and wraps the IRQ1 keyboard interrupt handler.
- `drivers/fb.h`, `drivers/fb.c` — Writes characters and colours to the 80x25 VGA text buffer (`0x000B8000`) and moves the hardware cursor via ports `0x3D4` and `0x3D5`.
- `drivers/keyboard.h`, `drivers/keyboard.c` — Sets up the 256-entry IDT, remaps the 8259 PIC, and handles PS/2 keyboard input on IRQ1.
- `iso/boot/grub/menu.lst` — GRUB Legacy config that loads `/boot/kernel.elf`.
- `Makefile` — Builds the kernel, packages the bootable ISO, and launches QEMU.

## What I Built

### Part 1: Booting, Calling C, and Screen Output
1. **Bootable ISO & `0xCAFEBABE`:** Putting the Multiboot header at the start of `.text` lets GRUB Legacy load `kernel.elf` at `0x00100000`, leave `0xCAFEBABE` in `eax`, and enter a safe spin loop once done.
2. **Jumping into C:** `loader.asm` sets up a 4 KB stack (`esp`) and calls `kmain` in C, alongside small helper functions (`sum_of_three`, `max_of_two`, `clamp_range`).
3. **Framebuffer & Cursor:** Instead of relying on standard C `printf`, `fb.c` writes `(character, attribute)` pairs straight into memory at `0x000B8000` and updates the blinking cursor through ports `0x3D4` and `0x3D5`. Running `make run-curses` picks a per-user telnet monitor port so multiple users on the server don't clash.

![ISO build and QEMU output](screenshots/genisoimage.png)

### Part 2: Keyboard Interrupts & Interactive Shell
To make the kernel respond to typing, I remapped PIC1 to `0x20..0x27` and PIC2 to `0x28..0x2F`, set up a 256-entry IDT, and pointed vector `0x21` (IRQ1) at `irq1_stub`. When a key is pressed, the handler reads the scancode from port `0x60` and sends the end-of-interrupt signal (`0x20`) back to port `0x20`.

On top of that, there is a simple text shell supporting `help`, `clear`, `echo <text>`, `about`, and basic `math`.

![Interactive kernel shell](screenshots/ws2-shell.png)

## Part 2: IDT, 8259 PIC, Keyboard IRQ1 & Basic Shell

* Remaps PIC1 to vectors `0x20..0x27` and PIC2 to `0x28..0x2F`.
* Installs a 256-entry IDT and routes IRQ1 (vector `0x21`) through `irq1_stub` to read scancodes from port `0x60` and send EOI (`0x20`) to port `0x20`.
* Provides an interactive framebuffer shell supporting `help`, `clear`, `echo <text>`, `about`, and `math`.
* Shell screenshot: `screenshots/ws2-shell.png`
