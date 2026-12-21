MB_MAGIC    equ 0x1BADB002                  ; Multiboot magic number
MB_FLAGS    equ 0                           ; no special request to GRUB
MB_CHECKSUM equ -(MB_MAGIC + MB_FLAGS)      ; MAGIC + FLAGS + CHECKSUM = 0

section .multiboot
align 4
    dd MB_MAGIC
    dd MB_FLAGS
    dd MB_CHECKSUM

section .bss
align 16
stack_bottom:
    resb 16384                              ; reserve 16 KiB for the stack
stack_top:

section .text
global _start
extern kmain

_start:
    cli                                     ; disable hardware interrupts
    mov esp, stack_top                      ; initialize the stack pointer
    xor ebp, ebp                            ; clear the base pointer (no previous stack frame)
    push ebx                                ; 2nd argument: Multiboot information structure
    push eax                                ; 1st argument: Multiboot magic number
    call kmain                              ; jump to the C kernel

.hang:
    cli                                     ; ensure interrupts remain disabled
    hlt                                     ; halt the CPU until the next interrupt
    jmp .hang