#include <stdint.h>
#include "console.h"
#include "keyboard.h"
#include "arch/x86/gdt.h"
#include "arch/x86/idt.h"
#include "arch/x86/pic.h"
#include "arch/x86/io.h"
#include "shell.h"

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002


void kernel_main(uint32_t magic, uint32_t multiboot_info_addr)
{
    (void)multiboot_info_addr;


    console_initialize();

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        console_write("MiniOS: Invalid bootloader magic.\n");

        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }
    gdt_initialize();
    idt_initialize();
    pic_initialize();
    
//pic excep test 
    uint8_t master_mask = inb(0x21);
uint8_t slave_mask = inb(0xA1);

if (master_mask != 0xFF || slave_mask != 0xFF) {
    console_write("PIC MASK CONFIGURATION FAILED!\n");
} else {
    console_write("PIC REMAPPED. ALL IRQs MASKED.\n");
}

    keyboard_initialize();

    //IDt exep test
    console_write("\nTesting breakpoint exception...\n");

__asm__ volatile ("int3");

console_write("Returned from breakpoint successfully!\n");

  keyboard_initialize();

    console_write("HariOS BOOTED SUCCESSFULLY\n");
    console_write("Kernel interrupt infrastructure initialized.\n");

    shell_run();
}


