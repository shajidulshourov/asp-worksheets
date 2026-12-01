#include "drivers/keyboard.h"

#define IDT_ENTRIES      256
#define CODE_SEGMENT     0x08
#define INT_GATE_32      0x8E

#define PIC1_CMD         0x20U
#define PIC1_DATA        0x21U
#define PIC2_CMD         0xA0U
#define PIC2_DATA        0xA1U
#define PIC_EOI          0x20U

#define ICW1_INIT        0x10U
#define ICW1_ICW4        0x01U
#define ICW4_8086        0x01U

#define KBD_DATA_PORT    0x60U
#define KBD_STATUS_PORT  0x64U
#define KBD_BUF_SIZE     128U

struct idt_entry {
    unsigned short offset_low;
    unsigned short selector;
    unsigned char zero;
    unsigned char type_attr;
    unsigned short offset_high;
} __attribute__((packed));

struct idt_ptr {
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

extern void idt_load(unsigned int idt_ptr_addr);
extern void irq1_stub(void);

static struct idt_entry idt[IDT_ENTRIES];
static struct idt_ptr idtp;

static volatile char kbd_buf[KBD_BUF_SIZE];
static volatile unsigned int kbd_head = 0;
static volatile unsigned int kbd_tail = 0;
static int shift_held = 0;

static const char scancode_lower[128] = {
    0,   27,  '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,   'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0,   '\\','z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0
};

static const char scancode_upper[128] = {
    0,   27,  '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0,   'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0,   '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0,   ' ', 0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    0,   0,   0
};

static inline void outb(unsigned short port, unsigned char val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline unsigned char inb(unsigned short port) {
    unsigned char ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static void idt_set_gate(unsigned char num, unsigned int handler) {
    idt[num].offset_low  = (unsigned short)(handler & 0xFFFFU);
    idt[num].selector    = CODE_SEGMENT;
    idt[num].zero        = 0;
    idt[num].type_attr   = INT_GATE_32;
    idt[num].offset_high = (unsigned short)((handler >> 16) & 0xFFFFU);
}

static void push_char(char c) {
    unsigned int next = (kbd_head + 1U) % KBD_BUF_SIZE;
    if (next != kbd_tail) {
        kbd_buf[kbd_head] = c;
        kbd_head = next;
    }
}

void idt_init(void) {
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt_set_gate((unsigned char)i, 0);
    }

    idt_set_gate(0x21, (unsigned int)irq1_stub);

    idtp.limit = (unsigned short)(sizeof(idt) - 1U);
    idtp.base  = (unsigned int)&idt;

    idt_load((unsigned int)&idtp);
}

void pic_remap(void) {
    outb(PIC1_CMD, ICW1_INIT | ICW1_ICW4);
    outb(PIC2_CMD, ICW1_INIT | ICW1_ICW4);

    outb(PIC1_DATA, 0x20U);
    outb(PIC2_DATA, 0x28U);

    outb(PIC1_DATA, 0x04U);
    outb(PIC2_DATA, 0x02U);

    outb(PIC1_DATA, ICW4_8086);
    outb(PIC2_DATA, ICW4_8086);

    outb(PIC1_DATA, (unsigned char)~(1U << 1));
    outb(PIC2_DATA, 0xFFU);
}

void keyboard_init(void) {
    while ((inb(KBD_STATUS_PORT) & 0x01U) != 0U) {
        (void)inb(KBD_DATA_PORT);
    }

    idt_init();
    pic_remap();
    __asm__ volatile ("sti");
}

void keyboard_irq_handler(void) {
    unsigned char status = inb(KBD_STATUS_PORT);
    if ((status & 0x01U) != 0U) {
        unsigned char scancode = inb(KBD_DATA_PORT);

        if (scancode == 0x2AU || scancode == 0x36U) {
            shift_held = 1;
        } else if (scancode == 0xAAU || scancode == 0xB6U) {
            shift_held = 0;
        } else if ((scancode & 0x80U) == 0U) {
            char ch = shift_held ? scancode_upper[scancode] : scancode_lower[scancode];
            if (ch != 0) {
                push_char(ch);
            }
        }
    }

    outb(PIC1_CMD, PIC_EOI);
}

int keyboard_has_char(void) {
    return kbd_head != kbd_tail;
}

char keyboard_getchar(void) {
    while (!keyboard_has_char()) {
        __asm__ volatile ("hlt");
    }
    char ch = kbd_buf[kbd_tail];
    kbd_tail = (kbd_tail + 1U) % KBD_BUF_SIZE;
    return ch;
}
