BITS 32

section .text

extern exception_handler
global isr_stub_table

; Exceptions that push an error code automatically.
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

%macro IRQ_STUB 2
global irq%1
irq%1:
    push dword 0
    push dword %2
    jmp irq_common
%endmacro

; CPU exceptions 0–31.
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
ISR_NO_ERROR 20
ISR_NO_ERROR 21
ISR_NO_ERROR 22
ISR_NO_ERROR 23
ISR_NO_ERROR 24
ISR_NO_ERROR 25
ISR_NO_ERROR 26
ISR_NO_ERROR 27
ISR_NO_ERROR 28
ISR_NO_ERROR 29
ISR_NO_ERROR 30
ISR_NO_ERROR 31

; Hardware IRQs: IRQ 0–15, IDT vectors 32–47.
IRQ_STUB 0, 32
IRQ_STUB 1, 33
IRQ_STUB 2, 34
IRQ_STUB 3, 35
IRQ_STUB 4, 36
IRQ_STUB 5, 37
IRQ_STUB 6, 38
IRQ_STUB 7, 39
IRQ_STUB 8, 40
IRQ_STUB 9, 41
IRQ_STUB 10, 42
IRQ_STUB 11, 43
IRQ_STUB 12, 44
IRQ_STUB 13, 45
IRQ_STUB 14, 46
IRQ_STUB 15, 47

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

extern irq_handler

irq_common:
    pusha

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

    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    cld

    ; Stack layout matches isr_common.
    ; [esp + 48] = vector
    mov eax, [esp + 48]
    sub eax, 32

    mov ebp, esp
    and esp, 0xFFFFFFF0
    sub esp, 12

    push eax
    call irq_handler

    mov esp, ebp

    pop eax
    mov gs, ax
    pop eax
    mov fs, ax
    pop eax
    mov es, ax
    pop eax
    mov ds, ax

    popa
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

align 4
global irq_stub_table

irq_stub_table:
    dd irq0, irq1, irq2, irq3
    dd irq4, irq5, irq6, irq7
    dd irq8, irq9, irq10, irq11
    dd irq12, irq13, irq14, irq15