[BITS 16]
[ORG 0x7C00]

mov ax, 0x2401
int 0x15

mov bx, 0x1000
mov es, bx
xor bx, bx

mov ah, 0x02
mov al, 32
mov ch, 0
mov cl, 2
mov dh, 0
int 0x13

cli
lgdt [GDT]
mov eax, cr0
or al, 1
mov cr0, eax
jmp 08h:PModeMain


GDT_START:
    dq 0
    CODE_SEGMENT_32:
        dw 0xFFFF
        dw 0
        db 0
        db 10011010b
        db 11001111b
        db 0
    
    DATA_SEGMENT_32:
        dw 0xFFFF
        dw 0
        db 0
        db 10010010b
        db 11001111b
        db 0 
GDT_END:


GDT:
    dw GDT_END - GDT_START - 1
    dd GDT_START

[BITS 32]
PModeMain:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    jmp 0x10000


times 510-($-$$) db 0
dw 0xAA55