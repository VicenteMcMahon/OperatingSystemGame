; rax, rcx, rdx, r8, r9, r10, r11, and xmm0-xmm5 are volatile
; rdx, rbp, rdi, rsi, r12, r13, r14, r15, and xmm6-xmm15 are non-volatile

; Calling C code: rcx, rdx, r8, r9, stack

format pe64 dll efi
entry _start
include 'main.inc'

section '.rodata' data readable
    GRAPHICS_OUTPUT_GUID            dd 0x9042a9de
                                    dw 0x23dc
                                    dw 0x4a38
                                    db 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a
    GRAPHICS_OUTPUT_PROTOCOL_MODE   EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE
    TEST_BACKGROUND_COLOR           dd 0x00333333
    TEST_COLOR                      dd 0x00ff0000
    SETUP_GDT_ENTRY 0, 0, 0, 0, GDT_TABLE
    SETUP_GDT_ENTRY 0x00400000, 0x003fffff, 0x9a, 0xc ; Example values from https://wiki.osdev.org/GDT_Tutorial.
    SETUP_GDT_ENTRY 0x00800000, 0x003fffff, 0x92, 0xc ; Example values from https://wiki.osdev.org/GDT_Tutorial.
                                    ; SETUP_GDT_ENTRY 0, 0, 0, 0
    GDT_TABLE_OFFSETS               dw GDT_TABLE_OFFSETS-GDT_TABLE
                                    dq GDT_TABLE
    ; SETUP_IDT_ENTRY 
    ; IDT_TABLE_OFFSETS               dw IDT_TABLE_OFFSETS-IDT_TABLE
    ;                                 dq IDT_TABLE

section '.data' data readable writeable
    image_handle                    dq ?
    system_table                    dq ?
    memory_map                      MEMORY_MAP_TYPE

section '.text' code executable readable

repeat_long_time: ; rcx: Number of times.
    cmp rcx, 0
    jne @f
    ret
@@:
    dec rcx
    jmp repeat_long_time

display_rectangle: ; rcx: x, rdx: y, r8: width, r9: height, frame_buffer, frame_buffer_size, *info, horizontal_resolution, color
    mov r10, rcx
    mov r11, rdx
    add r10, r8
    add r11, r9

    mov r13, rdx ; current_y
    dec r13
    mov r14, 4
.loop1:
    inc r13
    mov r12, rcx ; current_x
    cmp r13, r11
    je @f
.loop2:
    cmp r12, r10
    je .loop1
    ; je @f

    mov rax, r13
    mul DWORD [rsp + 8*2]
    add rax, r12
    mul r14

    mov r15d, DWORD [rsp + 8*1]
    mov rdi, [rsp + 8*5]
    mov DWORD [rdi + rax], r15d
    inc r12
    jmp .loop2
@@:
    ret

setup_gdt:
    lgdt tword [GDT_TABLE_OFFSETS]
    push 0x08 ; Index of the code segment.
    lea rax, [.reload_segments]
    push rax ; Set return address to reload segments. This type of return is required in long mode.
    retfq
.reload_segments:
    mov ax, 0x10 ; Index of data segment.
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    ret

setup_idt:
    lidt tword [IDT_TABLE_OFFSETS]
    ret

_start:
    ; Look into InstallMultipleProtocolInterfaces.
    sub rsp, 4*8 ; Add to stack.

    mov [image_handle], rcx
    mov [system_table], rdx

    mov r12, [rdx + EFI_SYSTEM_TABLE.BootServices] ; Boot Services

    lea rcx, [GRAPHICS_OUTPUT_GUID] ; GUID
    mov rdx, 0 ; Registration

    sub rsp, 8
    mov r8, rsp ; Interface
    call [r12 + EFI_BOOT_SERVICES.LocateProtocol]

    mov rax, [rsp]
    lea rbx, [GRAPHICS_OUTPUT_PROTOCOL_MODE]

    add rsp, 8

    mov rcx, [rax + EFI_GRAPHICS_OUTPUT_PROTOCOL.Mode] ; Graphics Mode

    mov r13d, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.MaxMode]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.MaxMode], r13d
    mov r13d, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Mode]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Mode], r13d
    mov r13, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Info]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Info], r13
    mov r13, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.SizeOfInfo]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.SizeOfInfo], r13
    mov r13, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferBase]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferBase], r13
    mov r13, [rcx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferSize]
    mov [rbx + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferSize], r13

    lea rcx, [memory_map + MEMORY_MAP_TYPE.MemoryMapSize]
    mov rdx, [memory_map + MEMORY_MAP_TYPE.MemoryMap]
    lea r8, [memory_map + MEMORY_MAP_TYPE.MapKey]
    lea r9, [memory_map + MEMORY_MAP_TYPE.DescriptorSize]
    lea r10, [memory_map + MEMORY_MAP_TYPE.DescriptorVersion]
    push r10
    call [r12 + EFI_BOOT_SERVICES.GetMemoryMap]
    add rsp, 1*8

    mov r8, [memory_map + MEMORY_MAP_TYPE.DescriptorSize]
    add r8, r8
    add [memory_map + MEMORY_MAP_TYPE.MemoryMapSize], r8

    mov rcx, EfiLoaderData
    mov rdx, [memory_map + MEMORY_MAP_TYPE.MemoryMapSize]
    lea r8, [memory_map + MEMORY_MAP_TYPE.MemoryMap]
    call [r12 + EFI_BOOT_SERVICES.AllocatePool]

    lea rcx, [memory_map + MEMORY_MAP_TYPE.MemoryMapSize]
    mov rdx, [memory_map + MEMORY_MAP_TYPE.MemoryMap]
    lea r8, [memory_map + MEMORY_MAP_TYPE.MapKey]
    lea r9, [memory_map + MEMORY_MAP_TYPE.DescriptorSize]
    lea r10, [memory_map + MEMORY_MAP_TYPE.DescriptorVersion]
    push r10
    call [r12 + EFI_BOOT_SERVICES.GetMemoryMap]
    add rsp, 1*8

    mov rcx, [image_handle]
    mov rdx, [memory_map + MEMORY_MAP_TYPE.MapKey]
    call [r12 + EFI_BOOT_SERVICES.ExitBootServices]
    ; Operating System starts here.
    cli
    call setup_gdt

    lea rax, [GRAPHICS_OUTPUT_PROTOCOL_MODE] ; Graphics Mode
    mov rbx, [rax + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.Info]

    push [rax + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferBase]
    push [rax + EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE.FrameBufferSize]
    push rbx
    mov rax, 0
    mov eax, [rbx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.PixelsPerScanLine]
    push rax
    mov eax, [TEST_BACKGROUND_COLOR]
    push rax

    mov rcx, 0
    mov rdx, 0
    mov rax, 0
    mov eax, [rbx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.HorizontalResolution]
    mov r8, rax
    mov eax, [rbx + EFI_GRAPHICS_OUTPUT_MODE_INFORMATION.VerticalResolution]
    mov r9, rax
    call display_rectangle

    mov rax, 0
    mov eax, [TEST_COLOR]
    mov [rsp], rax

    mov rcx, 0
    mov rdx, 0
    mov r8, 128
    mov r9, 128
    call display_rectangle

    add rsp, 5*8

program_end:
    ; cli
    hlt

section '.reloc' fixups data discardable