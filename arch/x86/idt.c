#include <stdint.h>
#include "idt.h"

#define KERNEL_CODE_SELECTOR 0x08
#define IDT_INTERRUPT_GATE   0x8E
extern void (*isr_stub_table[32])(void);
struct idt_entry {
    uint16_t offset_low;
    uint16_t selector;
    uint8_t  zero;
    uint8_t  type_attributes;
    uint16_t offset_high;
} __attribute__((packed));

struct idt_pointer {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct idt_entry idt[IDT_ENTRIES]
    __attribute__((aligned(16)));

static struct idt_pointer idtr;

extern void idt_load(const struct idt_pointer *pointer);

static void idt_set_gate(uint8_t vector, uintptr_t handler_address)
{
    idt[vector].offset_low =
        (uint16_t)(handler_address & 0xFFFF);

    idt[vector].selector = KERNEL_CODE_SELECTOR;
    idt[vector].zero = 0;
    idt[vector].type_attributes = IDT_INTERRUPT_GATE;

    idt[vector].offset_high =
        (uint16_t)((handler_address >> 16) & 0xFFFF);
}

void idt_initialize(void)
{
    /* Clear all 256 entries. */
    for (int i = 0; i < IDT_ENTRIES; i++) {
        idt[i].offset_low = 0;
        idt[i].selector = 0;
        idt[i].zero = 0;
        idt[i].type_attributes = 0;
        idt[i].offset_high = 0;
    }

    /* Install exception handlers for vectors 0–31. */
    for (int i = 0; i < 32; i++) {
        idt_set_gate(
            (uint8_t)i,
            (uintptr_t)isr_stub_table[i]
        );
    }

    /* Prepare IDTR. */
    idtr.limit = sizeof(idt) - 1;
    idtr.base = (uint32_t)(uintptr_t)&idt[0];

    /* Load the completed IDT. */
    idt_load(&idtr);
}

