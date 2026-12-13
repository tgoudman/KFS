MB_MAGIC    equ 0x1BADB002
MB_FLAGS    equ 0
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)

section .multiboot
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384              ; 16 KB for the stack
stack_top:

section .text
global _start
extern kmain                ; kmain is defined in kernel.c

_start:
    mov esp, stack_top      ; C needs a stack
    call kmain              ; jump into the C code
    cli
.hang:
    hlt
    jmp .hang