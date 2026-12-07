#include <stdint.h>
#include "gdt.h"

/*
 * 0: Null descriptor
 * 1: Kernel code segment
 * 2: Kernel data segment
 */
static uint64_t gdt[3] __attribute__((aligned(8)));

struct gdt_pointer {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct gdt_pointer gdtr;

extern void gdt_flush(const struct gdt_pointer *pointer);

void gdt_initialize(void)
{
    /* Null descriptor. */
    gdt[0] = 0x0000000000000000ULL;

    /* Kernel code: base 0, limit 4 GB, ring 0, executable/readable. */
    gdt[1] = 0x00CF9A000000FFFFULL;

    /* Kernel data: base 0, limit 4 GB, ring 0, writable. */
    gdt[2] = 0x00CF92000000FFFFULL;

    gdtr.limit = sizeof(gdt) - 1;
    gdtr.base = (uint32_t)(uintptr_t)&gdt[0];

    /* Tell the CPU to load our GDT. */
    gdt_flush(&gdtr);
}