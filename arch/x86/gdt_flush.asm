BITS 32

section .text
global gdt_flush

gdt_flush:
    ; The first function argument is at [esp + 4].
    mov eax, [esp + 4]

    ; Load the new GDT.
    lgdt [eax]

    ; Reload the data segment registers.
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    ; Reload CS using a far jump.
    jmp 0x08:.flush

.flush:
    ret