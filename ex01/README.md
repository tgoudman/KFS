# KFS-1

A small 32-bit kernel, booted by GRUB (Multiboot), that writes characters on the screen.

## Compilation

* `nasm -f elf32 boot.asm -o boot.o`
* `gcc -m32 -ffreestanding -fno-pie -fno-stack-protector -nostdlib -c kernel.c -o kernel.o`
* `ld -m elf_i386 -T linker.ld boot.o kernel.o -o kernel.bin`
* `grub-file --is-x86-multiboot kernel.bin && echo "Multiboot OK"`
* `qemu-system-i386 -kernel kernel.bin -display gtk`