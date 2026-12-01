%include "asm_io.inc"

%define NAME_MAX 63
%define MIN_COUNT 50
%define MAX_COUNT 100

segment .data
    prompt_name  db "Enter your name: ", 0
    prompt_count db "Enter how many times to print welcome (51-99): ", 0
    err_range    db "Error: count must be greater than 50 and less than 100.", 0
    welcome_pre  db "Welcome, ", 0
    welcome_post db "!", 0

segment .bss
    name_buf resb NAME_MAX + 1
    count    resd 1

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; Ask for name
    mov eax, prompt_name
    call print_string

    mov ebx, name_buf       ; pointer to current position in name_buf
    mov ecx, NAME_MAX       ; remaining characters allowed

.read_name_loop:
    call read_char          ; reads one char into AL
    cmp al, 10              ; newline?
    je .done_name
    cmp al, 0               ; EOF?
    je .done_name
    cmp ecx, 0              ; buffer full?
    jle .read_name_loop
    mov [ebx], al
    inc ebx
    dec ecx
    jmp .read_name_loop

.done_name:
    mov byte [ebx], 0       ; null-terminate the name string

    ; Ask for count
    mov eax, prompt_count
    call print_string
    call read_int           ; EAX = entered integer
    mov [count], eax

    ; Check: count > 50 and count < 100
    cmp eax, MIN_COUNT
    jle .invalid_count      ; if count <= 50, error
    cmp eax, MAX_COUNT
    jge .invalid_count      ; if count >= 100, error

    ; Loop count times
    mov ecx, [count]

.print_loop:
    cmp ecx, 0
    jle .done_program

    mov eax, welcome_pre
    call print_string
    mov eax, name_buf
    call print_string
    mov eax, welcome_post
    call print_string
    call print_nl

    dec ecx
    jmp .print_loop

.invalid_count:
    mov eax, err_range
    call print_string
    call print_nl

.done_program:
    popa
    mov eax, 0
    leave
    ret
