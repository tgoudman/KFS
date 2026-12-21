# Kernel From Scratch (KFS)

A minimalistic 32-bit x86 monolithic kernel booted via GRUB and compliant with the Multiboot specification.

---

## Current Features

- **Boot & Multiboot**: Compliant with Multiboot 1 specifications; loaded at `1M` by GRUB with a 16 KiB kernel stack.
- **VGA Driver**: 80x25 text mode (`0xB8000`) with hardware cursor manipulation, scrolling, and color attribute support.
- **PS/2 Keyboard**: Polling driver (scancode set 1) supporting US QWERTY layout, Shift, Caps Lock, backspace, and navigation keys.

---

## Project Structure

```text
.
├── grub.cfg
├── include
│   ├── gdt.h
│   ├── io.h
│   ├── keyboard.h
│   ├── printk.h
│   ├── shell.h
│   ├── string.h
│   ├── types.h
│   └── vga.h
├── linker.ld
├── Makefile
├── README.md
└── src
    ├── boot.asm
    ├── gdt.c
    ├── gdt_flush.asm
    ├── kernel.c
    ├── keyboard.c
    ├── printk.c
    ├── shell.c
    ├── string.c
    └── vga.c

```

---

## Requirements

Ensure the following packages are installed on your Linux host:
- `gcc` (with 32-bit multilib support)
- `nasm`
- `binutils` (`ld`)
- `grub-pc-bin`, `grub-common`, `xorriso`
- `qemu-system-i386`

---

## Build & Run

- **Build kernel binary:**
  ```bash
  make
  ```

- **Verify Multiboot header:**
  ```bash
  make check-header
  ```

- **Generate bootable ISO:**
  ```bash
  make kfs.iso
  ```

- **Launch in QEMU:**
  ```bash
  make run
  ```

- **Clean build artifacts:**
  ```bash
  make clean    # removes build/ and iso/
  make fclean   # removes kernel.bin and kfs.iso
  ```
