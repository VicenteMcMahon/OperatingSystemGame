format elf64 executable
entry _start
include 'main.inc'

; Calling C code: rcx, rdx, r8, r9, stack

segment readable
    INVALID_COMMAND_USAGE_TEXT1 db "Invalid usage: "
    INVALID_COMMAND_USAGE_TEXT2 db " <input file> <output file>", 0x0a

    ERROR_OPENING_FILE db "Error opening file.", 0x0a
    ERROR_PROCESSING_FILE db "Error processing file.", 0x0a

segment readable writeable
    input_file dq ?
    input_file_size dq ?

segment readable executable
string_length: ; rcx: string
    mov rax, 0
.loop:
    cmp BYTE [rcx + rax], 0x00
    je .exit

    inc rax
    jmp .loop
.exit:
    ret

memory_copy: ; rcx: output_buffer, rdx: input_buffer, r8: length
    mov rax, 0
.loop:
    cmp rax, r8
    je .exit
    mov rbx, [rdx + rax]
    mov [rcx + rax], rbx
    inc rax
    jmp .loop
.exit:
    ret

_start:
    cmp DWORD [rsp], ARGUMENT_COUNT
    jne invalid_command_usage

    ; mov rcx, [rsp + 8]
    ; call string_length

    mov rax, 0x02
    mov rdi, [rsp + 8 * 2]
    mov rsi, 0; Read Only
    syscall

    mov [input_file], rax

    cmp [input_file], 0
    jl file_opening_error

    sub rsp, 4*8

    sub rsp, STAT.size_of_struct
    
    mov rax, 0x05
    mov rdi, [input_file]
    mov rsi, rsp
    syscall

    mov r11, [rsp + STAT.st_size]
    ; sub r11, 1
    mov [input_file_size], r11

    add rsp, STAT.size_of_struct

    sub rsp, [input_file_size]
    
    mov rax, 0x00
    mov rdi, [input_file]
    mov rsi, rsp
    mov rdx, [input_file_size]
    syscall

    ; mov rax, 0x01
    ; mov rdi, 0x01
    ; mov rsi, rsp
    ; mov rdx, [input_file_size]
    ; syscall

    mov rcx, rsp
    sub rsp, FONT_PIXELS
    mov rdx, rsp
    mov r8, [input_file_size]
    call process_buffer

    cmp rax, 1
    je .continue1

    add rsp, FONT_PIXELS
    add rsp, [input_file_size]

    mov rax, 0x03
    mov rdi, [input_file]
    syscall

    jmp file_processing_error

.continue1:
    mov rax, 0x02
    mov rdi, [rsp - FONT_PIXELS - 8 * 3]
    mov rsi, 8*8*8+1 ; O_WRONLY | O_CREAT
    mov rdx, 6*8*8+4*8+0
    syscall

    mov r11, rax
    cmp rax, 0
    jge .continue1
    add rsp, FONT_PIXELS
    add rsp, [input_file_size]

    mov rax, 0x03
    mov rdi, [input_file]
    syscall

    jmp file_opening_error

.continue2:
    add rsp, FONT_PIXELS

    add rsp, [input_file_size]

    mov rax, 0x03
    mov rdi, [input_file]
    syscall

    add rsp, 8

    add rsp, 4*8

    mov rax, 0x3c
    mov rdi, 0
    syscall

file_opening_error:
    mov rax, 0x01
    mov rdi, 0
    lea rsi, [ERROR_OPENING_FILE]
    mov rdx, 20
    syscall

    mov rax, 0x3c
    mov rdi, 1
    syscall

file_processing_error:
    mov rax, 0x01
    mov rdi, 0
    lea rsi, [ERROR_PROCESSING_FILE]
    mov rdx, 23
    syscall

    mov rax, 0x3c
    mov rdi, 1
    syscall

invalid_command_usage:
    mov rcx, [rsp + 8]
    call string_length
    
    mov r11, rax
    add rax, 43
    mov r12, rax

    sub rsp, r12

    mov rcx, rsp
    lea rdx, [INVALID_COMMAND_USAGE_TEXT1]
    mov r8, 15
    call memory_copy

    add rcx, 15
    mov r13, rsp
    add r13, r12
    add r13, 8
    mov rdx, [r13]
    mov r8, r11
    call memory_copy

    add rcx, r11
    lea rdx, [INVALID_COMMAND_USAGE_TEXT2]
    mov r8, 28
    call memory_copy

    mov rax, 0x01
    mov rdi, 0x01
    mov rsi, rsp
    mov rdx, r12
    syscall

    add rsp, r12

    mov rax, 0x3c
    mov rdi, 0x01
    syscall

process_buffer: ; rcx: buffer, rdx: output_buffer, r8: input_buffer_size
    mov rax, 0
    mov rbx, 0
.loop:
    cmp rax, r8
    jne .continue
    cmp rbx, FONT_PIXELS-1
    je .exit_success
    jmp .exit_failed
.continue:
    cmp rbx, FONT_PIXELS
    je .exit_failed

    cmp BYTE [rcx + rax], '.'
    je .space
    cmp BYTE [rcx + rax], '*'
    je .fill

    inc rax
    jmp .loop
.space:
    mov BYTE [rdx + rbx], 0
    inc rbx
    inc rax
    jmp .loop
.fill:
    mov BYTE [rdx + rbx], 1
    inc rbx
    inc rax
    jmp .loop
.exit_success:
    mov rax, 1
    ret
.exit_failed:
    mov rax, 0
    ret