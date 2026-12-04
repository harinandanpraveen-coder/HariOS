BITS 32

section .multiboot
align 4

    dd 0x1BADB002
    dd 0x00000003
    dd -(0x1BADB002 + 0x00000003)

section .text
global _start
extern kernel_main

_start:
    cli
    cld

    mov esp, stack_top
    and esp, 0xFFFFFFF0

    ; Preserve the Multiboot information pointer and magic.
    sub esp, 8
    push ebx
    push eax
    call kernel_main

.hang:
    cli
    hlt
    jmp .hang

section .bss
align 16

stack_bottom:
    resb 16384
stack_top: