%include "asm_io.inc"

%define ARR_LEN 100

segment .data
    msg_sum db "Sum of array (1..100): ", 0

segment .bss
    arr resd ARR_LEN        ; array of 100 32-bit integers (4 bytes each)

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; Initialize arr[i] = i + 1 for i = 0..99
    mov ecx, 0              ; index i = 0

.init_loop:
    cmp ecx, ARR_LEN
    jge .init_done

    mov eax, ecx
    inc eax                 ; value = i + 1
    mov [arr + ecx*4], eax  ; store 32-bit int at arr + i*4

    inc ecx
    jmp .init_loop

.init_done:
    ; Sum elements of arr
    mov ecx, 0              ; index i = 0
    mov ebx, 0              ; running sum = 0

.sum_loop:
    cmp ecx, ARR_LEN
    jge .sum_done

    add ebx, [arr + ecx*4]  ; sum += arr[i]
    inc ecx
    jmp .sum_loop

.sum_done:
    mov eax, msg_sum
    call print_string
    mov eax, ebx
    call print_int
    call print_nl

    popa
    mov eax, 0
    leave
    ret
