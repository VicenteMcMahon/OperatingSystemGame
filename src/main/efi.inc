; Modified from here: http://x86asm.net/articles/uefi-programming-first-steps/.
; for 32/64 portability and automatic natural align in structure definitions

struc INT8 {
    . db ?
}
struc INT16 {
    align 2
    . dw ?
}
struc INT32 {
    align 4
    . dd ?
}
struc INT64 {
    align 8
    . dq ?
}
struc INTN {
    align 8
    . dq ?
}
struc PTR {
    align 8
    . dq ?
}

;symbols

EFIERR                                          = 0x8000000000000000
EFI_SUCCESS                                     = 0
EFI_LOAD_ERROR			                        = EFIERR or 1
EFI_INVALID_PARAMETER                           = EFIERR or 2
EFI_UNSUPPORTED 		                        = EFIERR or 3
EFI_BAD_BUFFER_SIZE		                        = EFIERR or 4
EFI_BUFFER_TOO_SMALL                            = EFIERR or 5
EFI_NOT_READY			                        = EFIERR or 6
EFI_DEVICE_ERROR		                        = EFIERR or 7
EFI_WRITE_PROTECTED		                        = EFIERR or 8
EFI_OUT_OF_RESOURCES                            = EFIERR or 9
EFI_VOLUME_CORRUPTED                            = EFIERR or 10
EFI_VOLUME_FULL 		                        = EFIERR or 11
EFI_NO_MEDIA			                        = EFIERR or 12
EFI_MEDIA_CHANGED		                        = EFIERR or 13
EFI_NOT_FOUND			                        = EFIERR or 14
EFI_ACCESS_DENIED		                        = EFIERR or 15
EFI_NO_RESPONSE 		                        = EFIERR or 16
EFI_NO_MAPPING			                        = EFIERR or 17
EFI_TIMEOUT                                     = EFIERR or 18
EFI_NOT_STARTED 		                        = EFIERR or 19
EFI_ALREADY_STARTED		                        = EFIERR or 20
EFI_ABORTED                                     = EFIERR or 21
EFI_ICMP_ERROR			                        = EFIERR or 22
EFI_TFTP_ERROR			                        = EFIERR or 23
EFI_PROTOCOL_ERROR		                        = EFIERR or 24

;helper macro for definition of relative structure member offsets

macro struct name {
    virtual at 0
        name name
    end virtual
}

;structures

struc EFI_TABLE_HEADER {
    .Signature                                  INT64 ; UINT64
    .Revision                                   INT32 ; UINT32
    .HeaderSize                                 INT32 ; UINT32
    .CRC32                                      INT32 ; UINT32
    .Reserved                                   INT32 ; UINT32
}
struct EFI_TABLE_HEADER

struc EFI_SYSTEM_TABLE {
    .Hdr                                        EFI_TABLE_HEADER ; EFI_TABLE_HEADER
    .FirmwareVendor                             PTR ; CHAR16
    .FirmwareRevision                           INT32 ; UINT32
    .ConsoleInHandle                            PTR ; EFI_HANDLE
    .ConIn                                      PTR ; EFI_SIMPLE_TEXT_INPUT_PROTOCOL
    .ConsoleOutHandle                           PTR ; EFI_HANDLE
    .ConOut                                     PTR ; EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL
    .StandardErrorHandle                        PTR ; EFI_HANDLE
    .StdErr                                     PTR ; EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL
    .RuntimeServices                            PTR ; EFI_RUNTIME_SERVICES
    .BootServices                               PTR ; EFI_BOOT_SERVICES
    .NumberOfTableEntries                       INTN ; UINTN
    .ConfigurationTable                         PTR ; EFI_CONFIGURATION_TABLE
}
struct EFI_SYSTEM_TABLE

struc EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    .Reset                                      PTR ; EFI_INPUT_RESET
    .ReadKeyStroke                              PTR ; EFI_INPUT_READ_KEY
    .WaitForKey                                 PTR ; EFI_EVENT = VOID*
}
struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL

struc EFI_INPUT_KEY {
    .ScanCode                                   INT16 ; UINT16
    .UnicodeChar                                INT16 ; CHAR16
}
struct EFI_INPUT_KEY

struc EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    .Reset                                      PTR ; EFI_TEXT_RESET
    .OutputString                               PTR ; EFI_TEXT_STRING
    .TestString                                 PTR ; EFI_TEXT_TEST_STRING
    .QueryMode                                  PTR ; EFI_TEXT_QUERY_MODE
    .SetMode                                    PTR ; EFI_TEXT_SET_MODE
    .SetAttribute                               PTR ; EFI_TEXT_SET_ATTRIBUTE
    .ClearScreen                                PTR ; EFI_TEXT_CLEAR_SCREEN
    .SetCursorPosition                          PTR ; EFI_TEXT_SET_CURSOR_POSITION
    .EnableCursor                               PTR ; EFI_TEXT_ENABLE_CURSOR
    .Mode                                       PTR ; SIMPLE_TEXT_OUTPUT_MODE
}
struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL

EFI_BOOT_SERVICES_SIGNATURE                     = 0x56524553544f4f42
;EFI_BOOT_SERVICES_REVISION                     = 2.11

struc EFI_BOOT_SERVICES {
    .Hdr                                        EFI_TABLE_HEADER

    ; Task Priority Services
    .RaiseTPL                                   PTR ;              EFI 1.0+ EFI_RAISE_TPL
    .RestoreTPL                                 PTR ;              EFI 1.0+ EFI_RESTORE_TPL

    ; Memory Services
    .AllocatePages                              PTR ; EFI 1.0+     EFI_ALLOCATE_PAGES
    .FreePages                                  PTR ; EFI 1.0+     EFI_FREE_PAGES
    .GetMemoryMap                               PTR ; EFI 1.0+     EFI_GET_MEMORY_MAP
    .AllocatePool                               PTR ; EFI 1.0+     EFI_ALLOCATE_POOL
    .FreePool                                   PTR ; EFI 1.0+     EFI_FREE_POOL
    
    ; Event & Timer Services
    .CreateEvent                                PTR ; EFI 1.0+     EFI_CREATE_EVENT
    .SetTimer                                   PTR ; EFI 1.0+     EFI_SET_TIMER
    .WaitForEvent                               PTR ; EFI 1.0+     EFI_WAIT_FOR_EVENT
    .SignalEvent                                PTR ; EFI 1.0+     EFI_SIGNAL_EVENT
    .CloseEvent                                 PTR ; EFI 1.0+     EFI_CLOSE_EVENT
    .CheckEvent                                 PTR ; EFI 1.0+     EFI_CHECK_EVENT

    ; Protocol Handler Services
    .InstallProtocolInterface                   PTR ; EFI 1.0+     EFI_INSTALL_PROTOCOL_INTERFACE
    .ReinstallProtocolInterface                 PTR ; EFI 1.0+     EFI_REINSTALL_PROTOCOL_INTERFACE
    .UninstallProtocolInterface                 PTR ; EFI 1.0+     EFI_UNINSTALL_PROTOCOL_INTERFACE
    .HandleProtocol                             PTR ; EFI 1.0+     EFI_HANDLE_PROTOCOL
    .Reserved                                   PTR ; EFI 1.0+     VOID*
    .RegisterProtocolNotify                     PTR ; EFI 1.0+     EFI_REGISTER_PROTOCOL_NOTIFY
    .LocateHandle                               PTR ; EFI 1.0+     EFI_LOCATE_HANDLE
    .LocateDevicePath                           PTR ; EFI 1.0+     EFI_LOCATE_DEVICE_PATH
    .InstallConfigurationTable                  PTR ; EFI 1.0+     EFI_INSTALL_CONFIGURATION_TABLE

    ; Image Services
    .LoadImage                                  PTR ; EFI 1.0+     EFI_IMAGE_UNLOAD
    .StartImage                                 PTR ; EFI 1.0+     EFI_IMAGE_START
    .Exit                                       PTR ; EFI 1.0+     EFI_EXIT
    .UnloadImage                                PTR ; EFI 1.0+     EFI_IMAGE_UNLOAD
    .ExitBootServices                           PTR ; EFI 1.0+     EFI_EXIT_BOOT_SERVICES

    ; Miscellaneous Services
    .GetNextMonotonicCount                      PTR ; EFI 1.0+     EFI_GET_NEXT_MONOTONIC_COUNT
    .Stall                                      PTR ; EFI 1.0+     EFI_STALL
    .SetWatchdogTimer                           PTR ; EFI 1.0+     EFI_SET_WATCHDOG_TIMER
    
    ; DriverSupport Services
    .ConnectController                          PTR ; EFI 1.1      EFI_CONNECT_CONTROLLER
    .DisconnectController                       PTR ; EFI 1.1+     EFI_DISCONNECT_CONTROLLER

    ; Open and Close Protocol Services
    .OpenProtocol                               PTR ; EFI 1.1+     EFI_OPEN_PROTOCOL
    .CloseProtocol                              PTR ; EFI 1.1+     EFI_CLOSE_PROTOCOL
    .OpenProtocolInformation                    PTR ; EFI 1.1+     EFI_OPEN_PROTOCOL_INFORMATION

    ; Library Services
    .ProtocolsPerHandle                         PTR ; EFI 1.1+     EFI_PROTOCOLS_PER_HANDLE
    .LocateHandleBuffer                         PTR ; EFI 1.1+     EFI_LOCATE_HANDLE_BUFFER
    .LocateProtocol                             PTR ; EFI 1.1+     EFI_LOCATE_PROTOCOL
    .InstallMultipleProtocolInterfaces          PTR ; EFI 1.1+     EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES
    .UninstallMultipleProtocolInterfaces        PTR ; EFI 1.1+*    EFI_UNINSTALL_MULTIPLE_PROTOCOL_INTERFACES

    ; 32-bit CRC Services
    .CalculateCrc32                             PTR ; EFI 1.1+     EFI_CALCULATE_CRC32

    ; Miscellaneous Services
    .CopyMem                                    PTR ; EFI 1.1+     EFI_COPY_MEM
    .SetMem                                     PTR ; EFI 1.1+     EFI_SET_MEM
    .CreateEventEx                              PTR ; UEFI 2.0+    EFI_CREATE_EVENT_EX
}
struct EFI_BOOT_SERVICES

struc EFI_GRAPHICS_OUTPUT_PROTOCOL {
    .QueryMode                                  PTR ; EFI_GRAPHICS_OUTPUT_PROTOCOL_QUERY_MODE 
    .SetMode                                    PTR ; EFI_GRAPHICS_OUTPUT_PROTOCOL_SET_MODE 
    .Blt                                        PTR ; EFI_GRAPHICS_OUTPUT_PROTOCOL_BLT 
    .Mode                                       PTR ; EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE *
}
struct EFI_GRAPHICS_OUTPUT_PROTOCOL

struc EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE {
    .MaxMode                                    INT32 ; UINT32
    .Mode                                       INT32 ; UINT32
    .Info                                       PTR ; EFI_GRAPHICS_OUTPUT_MODE_INFORMATION *
    .SizeOfInfo                                 INTN ; UINTN
    .FrameBufferBase                            PTR ; EFI_PHYSICAL_ADDRESS
    .FrameBufferSize                            INTN ; UINTN
}
struct EFI_GRAPHICS_OUTPUT_PROTOCOL_MODE

struc EFI_PIXEL_BITMASK {
    .RedMask                                    INT32 ; UINT32
    .GreenMask                                  INT32 ; UINT32
    .BlueMask                                   INT32 ; UINT32
    .ReservedMask                               INT32 ; UINT32
}
struct EFI_PIXEL_BITMASK

struc EFI_GRAPHICS_OUTPUT_MODE_INFORMATION {
    .Version                                    INT32 ; UINT32
    .HorizontalResolution                       INT32 ; UINT32
    .VerticalResolution                         INT32 ; UINT32
    .PixelFormat                                INT32 ; EFI_GRAPHICS_PIXEL_FORMAT(Not sure if it is an INTN in size.)
    .PixelInformation                           EFI_PIXEL_BITMASK ; EFI_PIXEL_BITMASK
    .PixelsPerScanLine                          INT32 ; UINT32
}
struct EFI_GRAPHICS_OUTPUT_MODE_INFORMATION;

struc EFI_MEMORY_DESCRIPTOR {
    .Type                                       INT32 ; UINT32
    .PhysicalStart                              INT64 ; EFI_PHYSICAL_ADDRESS
    .VirtualStart                               INT64 ; EFI_VIRTUAL_ADDRESS
    .NumberOfPages                              INT64 ; UINT64
    .Attribute                                  INT64 ; UINT64
}
struct EFI_MEMORY_DESCRIPTOR;


; enum EFI_GRAPHICS_OUTPUT_BLT_OPERATION
EfiBltVideoFill                                 = 0
EfiBltVideoToBltBuffer                          = 1
EfiBltBufferToVideo                             = 2
EfiBltVideoToVideo                              = 3
EfiGraphicsOutputBltOperationMax                = 4

; enum EFI_GRAPHICS_PIXEL_FORMAT
PixelRedGreenBlueReserved8BitPerColor           = 0
PixelBlueGreenRedReserved8BitPerColor           = 1
PixelBitMask                                    = 2
PixelBltOnly                                    = 3
PixelFormatMax                                  = 4

; enum EFI_MEMORY_TYPE
EfiReservedMemoryType                           = 0
EfiLoaderCode                                   = 1
EfiLoaderData                                   = 2
EfiBootServicesCode                             = 3
EfiBootServicesData                             = 4
EfiRuntimeServicesCode                          = 5
EfiRuntimeServicesData                          = 6
EfiConventionalMemory                           = 7
EfiUnusableMemory                               = 8
EfiACPIReclaimMemory                            = 9
EfiACPIMemoryNVS                                = 10
EfiMemoryMappedIO                               = 11
EfiMemoryMappedIOPortSpace                      = 12
EfiPalCode                                      = 13
EfiPersistentMemory                             = 14
EfiUnacceptedMemoryType                         = 15
EfiMaxMemoryType                                = 16