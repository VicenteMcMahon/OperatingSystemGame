# The project
This is an attempt of making a game 100% in assembly that is an operating system using UEFI to boot running on x86_64 chips.
So far I have made a square on the screen and I am working on displaying text and getting keyboard input.
I decided to exit boot services as they are not meant to be used by an operating system after the initial boot phase.

# Prerequisite for compilation
Fasm 1.73.33 assembler.

# How to compile?
Run `make`.
If you are using qemu to test and you are not on Linux copy bin/main into esp/efi and name it bootx64.efi.

The program bin/main should work on any x86_64 system that uses UEFI and shouldn't need to be recompiled on Windows computers.
bin/make_font is not portable to Windows or most other systems due to its use of Linux syscalls.

# How to run?
## Option 1(QEMU)
1. Ensure that OVMF is installed.
2. Make sure that the symlink of esp/efi/bootx64.efi is valid(it should be on Linux but it won't on Windows).
3. If not valid copy bin/main into esp/efi and name it bootx64.efi
4. Change directory to the root of this project.
5. Run this command:
`qemu-system-x86_64 \
  -bios PATH_TO_OVMF  \
  -drive file=fat:rw:esp,format=raw,media=disk \
  -m 256`
Where PATH_TO_OVMF is the path to the OVMF file.
Example path on my arch Linux system: /usr/share/ovmf/x64/OVMF.4m.fd

## Option 2(on your system)
Format a USB to be FAT32.

Copy bin/main into the USB.

Power off the computer and boot into the BIOS.
Then select boot from file and find the executable.