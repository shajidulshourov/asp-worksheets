#ifndef FB_H
#define FB_H

#define FB_WIDTH  80
#define FB_HEIGHT 25

enum fb_color {
    FB_BLACK         = 0,
    FB_BLUE          = 1,
    FB_GREEN         = 2,
    FB_CYAN          = 3,
    FB_RED           = 4,
    FB_MAGENTA       = 5,
    FB_BROWN         = 6,
    FB_LIGHT_GREY    = 7,
    FB_DARK_GREY     = 8,
    FB_LIGHT_BLUE    = 9,
    FB_LIGHT_GREEN   = 10,
    FB_LIGHT_CYAN    = 11,
    FB_LIGHT_RED     = 12,
    FB_LIGHT_MAGENTA = 13,
    FB_LIGHT_BROWN   = 14,
    FB_WHITE         = 15
};

void fb_set_color(unsigned char fg, unsigned char bg);
void fb_move(unsigned short x, unsigned short y);
void fb_clear(void);
void fb_putc(char c);
void fb_write(const char *str);
void fb_write_dec(int value);
void fb_write_hex(unsigned int value);

#endif
