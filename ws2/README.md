# Worksheet 2 — Bootable Kernel, Framebuffer & Interrupts (`UFCFWK-15-2`)

## Directory Layout

* `source/loader.asm` — Multiboot header (`0x1BADB002`), stack setup, and entry into `kmain`.
* `source/link.ld` — Linker script placing the kernel at `0x00100000` with `0x1000` section alignment.
* `source/kmain.c` — Kernel entry point, helper functions, and interactive shell.
* `source/interrupts.asm` — `lidt` helper and IRQ1 interrupt wrapper.
* `drivers/fb.h`, `drivers/fb.c` — VGA text framebuffer (`0x000B8000`) and hardware cursor (`0x3D4`/`0x3D5`) driver.
* `drivers/keyboard.h`, `drivers/keyboard.c` — IDT setup, 8259 PIC remapping, and PS/2 IRQ1 keyboard handler.
* `iso/boot/grub/menu.lst` — GRUB Legacy boot configuration for `/boot/kernel.elf`.
* `Makefile` — Build, ISO packaging, and QEMU targets.

## Part 1 — Task 1: Bootable ISO & `0xCAFEBABE`

The Multiboot header sits at the start of `.text` so GRUB Legacy loads `kernel.elf` at `0x00100000`, sets `eax` to `0xCAFEBABE`, and enters a spin loop.

## Part 1 — Task 2: Calling C from Assembly

`loader.asm` initializes a 4 KB `.bss` stack (`esp`) and calls `kmain` in C, alongside helper routines (`sum_of_three`, `max_of_two`, `clamp_range`).

## Part 1 — Task 3: Framebuffer Driver & 2D API

The framebuffer driver writes `(character, attribute)` pairs to `0x000B8000` (`80x25`) and updates the hardware cursor via I/O ports `0x3D4` and `0x3D5`. `make run-curses` picks a per-user telnet monitor port to avoid shared port conflicts.

* Build screenshot: `screenshots/genisoimage.png`

## Part 2: IDT, 8259 PIC, Keyboard IRQ1 & Basic Shell

* Remaps PIC1 to vectors `0x20..0x27` and PIC2 to `0x28..0x2F`.
* Installs a 256-entry IDT and routes IRQ1 (vector `0x21`) through `irq1_stub` to read scancodes from port `0x60` and send EOI (`0x20`) to port `0x20`.
* Provides an interactive framebuffer shell supporting `help`, `clear`, `echo <text>`, `about`, and `math`.
* Shell screenshot: `screenshots/ws2-shell.png`
