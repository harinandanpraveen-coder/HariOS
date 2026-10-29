#include <stdint.h>

#define VGA_MEMORY ((volatile uint16_t *)0xB8000)
#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_COLOR  0x0F

#define MULTIBOOT_BOOTLOADER_MAGIC 0x2BADB002

static void clear_screen(void)
{
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEMORY[i] = ((uint16_t)VGA_COLOR << 8) | ' ';
    }
}

static void print_string(const char *text)
{
    static unsigned int position = 0;

    while (*text != '\0' && position < VGA_WIDTH * VGA_HEIGHT) {
        if (*text == '\n') {
            position = ((position / VGA_WIDTH) + 1) * VGA_WIDTH;
        } else {
            VGA_MEMORY[position++] =
                ((uint16_t)VGA_COLOR << 8) | (uint8_t)*text;
        }

        if (position >= VGA_WIDTH * VGA_HEIGHT) {
            break;
        }

        text++;
    }
}

void kernel_main(uint32_t magic, uint32_t multiboot_info_addr)
{
    (void)multiboot_info_addr;

    clear_screen();

    if (magic != MULTIBOOT_BOOTLOADER_MAGIC) {
        print_string("MiniOS: Invalid bootloader magic.\n");
        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }

    print_string("HariOS BOOTED SUCCESSFULLY\n");
    print_string("Custom C kernel running under GRUB.\n");
    print_string("Day 4: First boot milestone achieved.\n");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}