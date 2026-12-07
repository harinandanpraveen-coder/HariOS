#include <stdint.h>
#include "console.h"
#include "keyboard.h"
#include "arch/x86/gdt.h"
#include "arch/x86/idt.h"
#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002


void kernel_main(uint32_t magic, uint32_t multiboot_info_addr)
{
    (void)multiboot_info_addr;

gdt_initialize();
idt_initialize();
    console_initialize();

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        console_write("MiniOS: Invalid bootloader magic.\n");

        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }

    keyboard_initialize();

    console_write("HariOS BOOTED SUCCESSFULLY\n");
    console_write("Day 6: Keyboard driver initialized.\n");
    console_write("Type something below:\n\n");

    while (1) {
        char c = keyboard_getchar();

        if (c == '\b') {
            console_backspace();
        } else {
            console_putc(c);
        }
    }
}


