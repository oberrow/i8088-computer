; src/boot.asm

; Copyright (c) 2026 Omar Berrow

BITS 16
CPU 8086

global btldr_handoff
btldr_handoff:
    cli
    cld

    xor bp,bp
    xor sp,sp
    xor bx,bx
    xor cx,cx
    xor dx,dx
    xor si,si
    xor di,di
    xor ax,ax

    mov dl, 0x80
    
    jmp 0x00:0x7c00