#include "drivers/fb.h"
#include "drivers/keyboard.h"

#define LINE_MAX 80

int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

int max_of_two(int x, int y) {
    return (x > y) ? x : y;
}

int clamp_range(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

static int str_eq(const char *a, const char *b) {
    unsigned int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

static int starts_with(const char *str, const char *prefix) {
    unsigned int i = 0;
    while (prefix[i] != '\0') {
        if (str[i] != prefix[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

static void print_prompt(void) {
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("os> ");
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
}

static void execute_command(const char *cmd) {
    if (cmd[0] == '\0') {
        return;
    }

    if (str_eq(cmd, "help")) {
        fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
        fb_write("Commands: help, clear, echo <text>, about, math\n");
    } else if (str_eq(cmd, "clear")) {
        fb_clear();
    } else if (starts_with(cmd, "echo ")) {
        fb_set_color(FB_WHITE, FB_BLACK);
        fb_write(cmd + 5);
        fb_putc('\n');
    } else if (str_eq(cmd, "about")) {
        fb_set_color(FB_LIGHT_BROWN, FB_BLACK);
        fb_write("x86 Freestanding Kernel - IDT, PIC IRQ1 & 2D VGA Shell\n");
    } else if (str_eq(cmd, "math")) {
        int s = sum_of_three(10, 20, 30);
        int m = max_of_two(s, 45);
        int c = clamp_range(m, 0, 100);
        fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
        fb_write("sum=");
        fb_write_dec(s);
        fb_write(" max=");
        fb_write_dec(m);
        fb_write(" clamp=");
        fb_write_dec(c);
        fb_putc('\n');
    } else {
        fb_set_color(FB_LIGHT_RED, FB_BLACK);
        fb_write("Unknown command. Type 'help'.\n");
    }
    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
}

void kmain(void) {
    char line[LINE_MAX];
    unsigned int len = 0;

    fb_set_color(FB_LIGHT_GREY, FB_BLACK);
    fb_clear();

    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_write("Tiny OS Booted - Framebuffer, IRQ1 Keyboard & Shell Ready\n");
    fb_set_color(FB_LIGHT_CYAN, FB_BLACK);
    fb_write("Type 'help' and press Enter.\n\n");

    keyboard_init();
    print_prompt();

    for (;;) {
        char ch = keyboard_getchar();

        if (ch == '\n') {
            line[len] = '\0';
            fb_putc('\n');
            execute_command(line);
            len = 0;
            print_prompt();
        } else if (ch == '\b') {
            if (len > 0) {
                len--;
                fb_putc('\b');
            }
        } else if (len + 1U < LINE_MAX) {
            line[len++] = ch;
            fb_putc(ch);
        }
    }
}
