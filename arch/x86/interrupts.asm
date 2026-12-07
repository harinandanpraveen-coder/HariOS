BITS 32

section .text

extern exception_handler
global isr_stub_table

; Exceptions that push an error code automatically.
%macro ISR_ERROR 1
global isr%1
isr%1:
    push dword %1
    jmp isr_common
%endmacro

; Exceptions that do not push an error code.
%macro ISR_NO_ERROR 1
global isr%1
isr%1:
    push dword 0
    push dword %1
    jmp isr_common
%endmacro

; Generate exception stubs for vectors 0–31.
ISR_NO_ERROR 0
ISR_NO_ERROR 1
ISR_NO_ERROR 2
ISR_NO_ERROR 3
ISR_NO_ERROR 4
ISR_NO_ERROR 5
ISR_NO_ERROR 6
ISR_NO_ERROR 7
ISR_ERROR    8
ISR_NO_ERROR 9
ISR_ERROR    10
ISR_ERROR    11
ISR_ERROR    12
ISR_ERROR    13
ISR_ERROR    14
ISR_NO_ERROR 15
ISR_NO_ERROR 16
ISR_ERROR    17
ISR_NO_ERROR 18
ISR_NO_ERROR 19
ISR_ERROR    20
ISR_ERROR    21
ISR_NO_ERROR 22
ISR_NO_ERROR 23
ISR_NO_ERROR 24
ISR_NO_ERROR 25
ISR_NO_ERROR 26
ISR_NO_ERROR 27
ISR_NO_ERROR 28
ISR_ERROR    29
ISR_ERROR    30
ISR_NO_ERROR 31

; Common exception handler.
isr_common:
    ; Save general-purpose registers.
    pusha

    ; Save segment registers.
    xor eax, eax
    mov ax, ds
    push eax

    xor eax, eax
    mov ax, es
    push eax

    xor eax, eax
    mov ax, fs
    push eax

    xor eax, eax
    mov ax, gs
    push eax

    ; Load kernel data segments.
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; Ensure C code runs with the direction flag cleared.
    cld

    ; Stack layout here:
    ; [esp + 48] = vector
    ; [esp + 52] = error code
    mov eax, [esp + 48]
    mov edx, [esp + 52]

    ; Preserve the original stack and align for the C call.
    mov ebp, esp
    and esp, 0xFFFFFFF0
    sub esp, 8

    ; C arguments: exception_handler(vector, error_code)
    push edx
    push eax
    call exception_handler

    ; Restore the original stack.
    mov esp, ebp

    ; Restore segment registers.
    pop eax
    mov gs, ax

    pop eax
    mov fs, ax

    pop eax
    mov es, ax

    pop eax
    mov ds, ax

    popa

    ; Remove vector and error code.
    add esp, 8

    iretd


section .rodata
align 4

; Table of exception stub addresses.
isr_stub_table:
    dd isr0,  isr1,  isr2,  isr3
    dd isr4,  isr5,  isr6,  isr7
    dd isr8,  isr9,  isr10, isr11
    dd isr12, isr13, isr14, isr15
    dd isr16, isr17, isr18, isr19
    dd isr20, isr21, isr22, isr23
    dd isr24, isr25, isr26, isr27
    dd isr28, isr29, isr30, isr31