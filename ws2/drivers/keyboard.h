#ifndef KEYBOARD_H
#define KEYBOARD_H

void idt_init(void);
void pic_remap(void);
void keyboard_init(void);
int keyboard_has_char(void);
char keyboard_getchar(void);

#endif
