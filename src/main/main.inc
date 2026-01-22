include 'efi.inc'

struc MEMORY_MAP_TYPE {
    .MemoryMapSize                      INTN ; UINTN
    .MemoryMap                          PTR ; EFI_MEMORY_DESCRIPTOR *
    .MapKey                             INTN ; UINTN
    .DescriptorSize                     INTN ; UINTN
    .DescriptorVersion                  INT32 ; UINT32
}
struct MEMORY_MAP_TYPE

GDT_ENTRY_ACCESS_BYTE_SET_PR            = 1 shl 7 ; 0: invalid sectors, 1: valid sectors.
GDT_ENTRY_ACCESS_BYTE_SET_PRIVL_DRIVER  = 1 shl 6
GDT_ENTRY_ACCESS_BYTE_SET_PRIVL_USER    = (1 shl 6) or (1 shl 5)
GDT_ENTRY_ACCESS_BYTE_SET_S             = 1 shl 4 ; 0: system segments, 1: other segments.
GDT_ENTRY_ACCESS_BYTE_SET_EX            = 1 shl 3 ; 0: data only, 1: code.
GDT_ENTRY_ACCESS_BYTE_SET_DC            = 1 shl 2 ; 0: segment grows up, 1 segment grows down.
GDT_ENTRY_ACCESS_BYTE_SET_RW            = 1 shl 1 ; Set read write.

GDT_ENTRY_FLAGS_SET_GR                  = 1 shl 7 ; 0: 1 B granularity, 1: 4 KiB granularity.
GDT_ENTRY_FLAGS_SET_SZ                  = 1 shl 6 ; 0: 16 bit protected mode, 1: 32 bit protected mode.

; Based on C code from here https://wiki.osdev.org/GDT_Tutorial.
macro SETUP_GDT_ENTRY base, limit, access_byte, gdt_flags {
                                        db (limit) and 0xff
                                        db ((limit) shr 8) and 0xff
                                        db (base) and 0xff
                                        db ((base) shr 8) and 0xff
                                        db ((base) shr 16) and 0xff
                                        db (access_byte)
                                        db ((limit) shr 16) and 0xff or ((gdt_flags) shl 4)
                                        db ((base) shr 24) and 0xff
}
macro SETUP_GDT_ENTRY base, limit, access_byte, gdt_flags, name {
    name                                db (limit) and 0xff
                                        db ((limit) shr 8) and 0xff
                                        db (base) and 0xff
                                        db ((base) shr 8) and 0xff
                                        db ((base) shr 16) and 0xff
                                        db (access_byte)
                                        db ((limit) shr 16) and 0xff or ((gdt_flags) shl 4)
                                        db ((base) shr 24) and 0xff
}

macro SETUP_IDT_ENTRY isr, kernel_cs, ist, attributes {
                                        dw isr and 0xff
                                        dw kernel_cs
                                        db ist
                                        db attributes
                                        dw (isr shr 16) and 0xff ; The higher 16 bits of the lower 32 bits.
                                        dd (isr shr 32)
                                        dd 0
}
macro SETUP_IDT_ENTRY offset, kernel_cs, ist, attributes, name {
    name                                dw offset and 0xffff
                                        dw kernel_cs
                                        db ist ; Bits 0 to 2 hold the interrupt stack table offset.
                                        db attributes
                                        dw (offset shr 16) and 0xffff ; The higher 16 bits of the lower 32 bits.
                                        dd (offset shr 32)
                                        dd 0
}