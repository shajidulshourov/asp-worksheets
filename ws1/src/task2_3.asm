%include "asm_io.inc"

%define ARR_LEN 100

segment .data
    prompt_start db "Enter start index (1-100): ", 0
    prompt_end   db "Enter end index (1-100): ", 0
    err_range    db "Error: invalid range (must satisfy 1 <= start <= end <= 100).", 0
    msg_range_sum db "Sum of selected range: ", 0

segment .bss
    arr       resd ARR_LEN
    start_val resd 1
    end_val   resd 1

segment .text
    global asm_main

asm_main:
    enter 0, 0
    pusha

    ; Initialize arr[i] = i + 1 for i = 0..99
    mov ecx, 0

.init_loop:
    cmp ecx, ARR_LEN
    jge .init_done

    mov eax, ecx
    inc eax
    mov [arr + ecx*4], eax
    inc ecx
    jmp .init_loop

.init_done:
    ; Read start
    mov eax, prompt_start
    call print_string
    call read_int
    mov [start_val], eax

    ; Read end
    mov eax, prompt_end
    call print_string
    call read_int
    mov [end_val], eax

    ; Validate: 1 <= start_val <= end_val <= 100
    mov eax, [start_val]
    cmp eax, 1
    jl .invalid_range

    mov ebx, [end_val]
    cmp ebx, ARR_LEN
    jg .invalid_range

    cmp eax, ebx
    jg .invalid_range

    ; Convert 1-based start/end to 0-based indices: start_idx = start - 1, end_idx = end - 1
    dec eax                 ; EAX = start index (0..99)
    dec ebx                 ; EBX = end index (0..99)
    mov ecx, eax            ; loop index i = start index
    mov edx, 0              ; running sum = 0

.range_sum_loop:
    cmp ecx, ebx
    jg .range_sum_done

    add edx, [arr + ecx*4]
    inc ecx
    jmp .range_sum_loop

.range_sum_done:
    mov eax, msg_range_sum
    call print_string
    mov eax, edx
    call print_int
    call print_nl
    jmp .done

.invalid_range:
    mov eax, err_range
    call print_string
    call print_nl

.done:
    popa
    mov eax, 0
    leave
    ret
