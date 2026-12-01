#include "drivers/fb.h"

#define FB_ADDR_BASE      0x000B8000U
#define FB_CMD_PORT       0x3D4U
#define FB_DATA_PORT      0x3D5U
#define FB_HIGH_BYTE_CMD  14U
#define FB_LOW_BYTE_CMD   15U

static volatile unsigned short *const fb_mem = (volatile unsigned short *)FB_ADDR_BASE;
static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_attr = (FB_LIGHT_GREY & 0x0F) | ((FB_BLACK & 0x0F) << 4);

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static unsigned char make_cell_attr(void) {
    return current_attr;
}

static unsigned short make_vga_entry(char ch, unsigned char attr) {
    return (unsigned short)(unsigned char)ch | ((unsigned short)attr << 8);
}

static void sync_hardware_cursor(void) {
    unsigned short pos = (unsigned short)(cursor_y * FB_WIDTH + cursor_x);
    outb(FB_CMD_PORT, (unsigned char)FB_HIGH_BYTE_CMD);
    outb(FB_DATA_PORT, (unsigned char)((pos >> 8) & 0xFFU));
    outb(FB_CMD_PORT, (unsigned char)FB_LOW_BYTE_CMD);
    outb(FB_DATA_PORT, (unsigned char)(pos & 0xFFU));
}

static void scroll_if_needed(void) {
    if (cursor_y < FB_HEIGHT) {
        return;
    }

    unsigned char blank_attr = make_cell_attr();
    unsigned short blank = make_vga_entry(' ', blank_attr);

    for (unsigned short row = 1; row < FB_HEIGHT; row++) {
        for (unsigned short col = 0; col < FB_WIDTH; col++) {
            fb_mem[(row - 1) * FB_WIDTH + col] = fb_mem[row * FB_WIDTH + col];
        }
    }

    for (unsigned short col = 0; col < FB_WIDTH; col++) {
        fb_mem[(FB_HEIGHT - 1) * FB_WIDTH + col] = blank;
    }

    cursor_y = FB_HEIGHT - 1;
}

void fb_set_color(unsigned char fg, unsigned char bg) {
    current_attr = (unsigned char)((fg & 0x0FU) | ((bg & 0x0FU) << 4));
}

void fb_move(unsigned short x, unsigned short y) {
    if (x < FB_WIDTH) {
        cursor_x = x;
    }
    if (y < FB_HEIGHT) {
        cursor_y = y;
    }
    sync_hardware_cursor();
}

void fb_clear(void) {
    unsigned short blank = make_vga_entry(' ', make_cell_attr());
    for (unsigned int i = 0; i < (unsigned int)(FB_WIDTH * FB_HEIGHT); i++) {
        fb_mem[i] = blank;
    }
    cursor_x = 0;
    cursor_y = 0;
    sync_hardware_cursor();
}

void fb_putc(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        scroll_if_needed();
        sync_hardware_cursor();
        return;
    }

    if (c == '\r') {
        cursor_x = 0;
        sync_hardware_cursor();
        return;
    }

    if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = FB_WIDTH - 1;
        }
        fb_mem[cursor_y * FB_WIDTH + cursor_x] = make_vga_entry(' ', make_cell_attr());
        sync_hardware_cursor();
        return;
    }

    fb_mem[cursor_y * FB_WIDTH + cursor_x] = make_vga_entry(c, make_cell_attr());
    cursor_x++;
    if (cursor_x >= FB_WIDTH) {
        cursor_x = 0;
        cursor_y++;
        scroll_if_needed();
    }
    sync_hardware_cursor();
}

void fb_write(const char *str) {
    if (!str) {
        return;
    }
    for (unsigned int i = 0; str[i] != '\0'; i++) {
        fb_putc(str[i]);
    }
}

void fb_write_dec(int value) {
    char buf[16];
    int idx = 0;
    unsigned int mag;

    if (value < 0) {
        fb_putc('-');
        mag = (unsigned int)(-(value + 1)) + 1U;
    } else {
        mag = (unsigned int)value;
    }

    if (mag == 0U) {
        fb_putc('0');
        return;
    }

    while (mag > 0U && idx < (int)sizeof(buf)) {
        buf[idx++] = (char)('0' + (mag % 10U));
        mag /= 10U;
    }

    while (idx > 0) {
        fb_putc(buf[--idx]);
    }
}

void fb_write_hex(unsigned int value) {
    const char hex_digits[] = "0123456789ABCDEF";
    fb_write("0x");
    for (int shift = 28; shift >= 0; shift -= 4) {
        fb_putc(hex_digits[(value >> shift) & 0x0FU]);
    }
}
