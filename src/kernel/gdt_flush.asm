[bits 32]
global gdt_flush

gdt_flush:
mov eax, [esp+4]  ; I HATE writing assembly code
lgdt [eax] ; list

mov ax, 0x10 ; kernel data selector
mov ds, ax
mov es, ax
mov fs, ax
mov gs, ax
mov ss, ax

jmp 0x08:.reload
.reload:
ret