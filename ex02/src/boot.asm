MB_MAGIC    equ 0x1BADB002                  ; signature GRUB looks for
MB_FLAGS    equ 0                           ; no special request to GRUB
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)      ; MAGIC + FLAGS + CHECKSUM = 0

section .multiboot                          ; placed first by linker.ld
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384                              ; 16 KB for the stack
stack_top:

section .text
global _start
extern kmain                                ; defined in kernel.c

_start:
    mov esp, stack_top                      ; C needs a stack
    call kmain                              ; enter the C code
    cli                                     ; disable interrupts
.hang:
    hlt                                     ; stop the CPU until an interrupt
    jmp .hang