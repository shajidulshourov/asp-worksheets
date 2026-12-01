section .note.GNU-stack noalloc noexec nowrite progbits

global idt_load
global irq1_stub
extern keyboard_irq_handler

section .text
idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret

irq1_stub:
    pusha
    call keyboard_irq_handler
    popa
    iretd
