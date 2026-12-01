AS = nasm
ASFLAGS = -f elf
CC = gcc
CFLAGS = -I. -m32 -ffreestanding -fno-stack-protector -nostdlib -nostdinc -Wall -Wextra -Werror -c
LD = ld
LDFLAGS = -T source/link.ld -melf_i386

ISO_DIR = iso
GRUB_DIR = $(ISO_DIR)/boot/grub
STAGE2 = /opt/os/stage2_eltorito

KERNEL_ELF = kernel.elf
ISO_IMG = os.iso
OBJS = source/loader.o source/interrupts.o source/kmain.o drivers/fb.o drivers/keyboard.o

.PHONY: all iso run run-curses clean

all: $(ISO_IMG)

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

$(KERNEL_ELF): $(OBJS) source/link.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

$(ISO_IMG): $(KERNEL_ELF) $(GRUB_DIR)/menu.lst
	cp $(STAGE2) $(GRUB_DIR)/
	cp $(KERNEL_ELF) $(ISO_DIR)/boot/
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o $(ISO_IMG) \
		$(ISO_DIR)

run: $(ISO_IMG)
	qemu-system-i386 -nographic -boot d -cdrom $(ISO_IMG) -m 32 -d cpu -D logQ.txt

run-curses: $(ISO_IMG)
	@PORT=$$((45000 + $$(id -u) % 10000)); \
	echo "QEMU monitor telnet port: $$PORT"; \
	qemu-system-i386 -display curses -monitor telnet::$$PORT,server,nowait -serial mon:stdio -boot d -cdrom $(ISO_IMG) -m 32 -d cpu -D logQ.txt

clean:
	rm -f $(OBJS) $(KERNEL_ELF) $(ISO_IMG) $(ISO_DIR)/boot/kernel.elf $(GRUB_DIR)/stage2_eltorito logQ.txt
