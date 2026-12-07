CC      = gcc
AS      = nasm
LD      = ld

CFLAGS  = -m32 -ffreestanding -fno-builtin -fno-stack-protector -fno-pie -nostdlib -nodefaultlibs -Wall -Wextra
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld

KERNEL  = kernel.bin
ISO     = kfs.iso
OBJS    = boot.o kernel.o

all: $(KERNEL)

boot.o: boot.asm
	$(AS) $(ASFLAGS) $< -o $@

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) $(OBJS) -o $@

check-header: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL) && echo "Multiboot header OK"

$(ISO): $(KERNEL) iso/boot/grub/grub.cfg
	mkdir -p iso/boot
	cp $(KERNEL) iso/boot/$(KERNEL)
	grub-mkrescue -o $(ISO) iso

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -display gtk

clean:
	rm -f $(OBJS) $(KERNEL) $(ISO)
	rm -f iso/boot/$(KERNEL)

re: clean all

.PHONY: all check-header run clean re
