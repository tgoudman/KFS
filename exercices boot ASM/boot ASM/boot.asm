; run the below code to try
; nasm -f bin ./boot.asm -o ./boot.bin
; qemu-system-x86_64 -hda ./boot.bin

ORG 0x7c00
BITS 16

start:
    xor ax, ax          ; ax = 0
    mov ds, ax          ; ds = 0, so [si] reads at the right place
    mov si, message     ; si, source index: take the function and put in the register
    call print          ; call print
    jmp $               ; infinite loop when it is finished

print:
    mov bh, 0           ; page number 0
.loop:
    lodsb               ; read one byte and move
    cmp al, 0           ; compare al, 0
    je .done            ; jump if equal
    call print_char     ; call print_char
    jmp .loop           ; jump .loop
.done:
    ret                 ; return to caller

print_char:
    mov ah, 0eh         ; choose function BIOS
    int 0x10            ; call BIOS video
    ret                 ; return at print

message: db '42', 0     ; define byte

times 510-($ - $$) db 0 ; fill 0 bytes until the end
dw 0xAA55               ; define word, always write this at the end

; ---   references   --- ;

; AH = 0Eh
; AL = character to write
; BH = page number (byte high)
; BL = foreground color (byte low)
; BX = fill BL and BH at the same time