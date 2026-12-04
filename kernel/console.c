
#include <stdint.h>
#include "console.h"
#include "arch/x86/io.h"

#define VGA_MEMORY    ((volatile uint16_t *)0xB8000)
#define VGA_WIDTH     80
#define VGA_HEIGHT    25
#define VGA_COLOR     0x0F
#define VGA_CTRL_PORT 0x3D4
#define VGA_DATA_PORT 0x3D5

static unsigned int row = 0;
static unsigned int column = 0;
static uint8_t row_wrapped[VGA_HEIGHT];

static void update_cursor(void)
{
    uint16_t pos = (uint16_t)(row * VGA_WIDTH + column);

    outb(VGA_CTRL_PORT, 0x0F);
    outb(VGA_DATA_PORT, (uint8_t)(pos & 0xFF));
    outb(VGA_CTRL_PORT, 0x0E);
    outb(VGA_DATA_PORT, (uint8_t)((pos >> 8) & 0xFF));
}

static uint16_t make_vga_entry(char c)
{
    return ((uint16_t)VGA_COLOR << 8) | (uint8_t)c;
}

void console_clear(void)
{
    for (unsigned int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VGA_MEMORY[i] = make_vga_entry(' ');
    }

    for (unsigned int y = 0; y < VGA_HEIGHT; y++) {
        row_wrapped[y] = 0;
    }

    row = 0;
    column = 0;
    update_cursor();
}

static void scroll_if_needed(void)
{
    if (row < VGA_HEIGHT) {
        return;
    }

    for (unsigned int y = 1; y < VGA_HEIGHT; y++) {
        for (unsigned int x = 0; x < VGA_WIDTH; x++) {
            VGA_MEMORY[(y - 1) * VGA_WIDTH + x] =
                VGA_MEMORY[y * VGA_WIDTH + x];
        }
        row_wrapped[y - 1] = row_wrapped[y];
    }

    for (unsigned int x = 0; x < VGA_WIDTH; x++) {
        VGA_MEMORY[(VGA_HEIGHT - 1) * VGA_WIDTH + x] =
            make_vga_entry(' ');
    }

    row_wrapped[VGA_HEIGHT - 1] = 0;
    row = VGA_HEIGHT - 1;
}

static void console_putc_raw(char c)
{
    if (c == '\b') {
        if (column > 0) {
            column--;
            VGA_MEMORY[row * VGA_WIDTH + column] = make_vga_entry(' ');
        } else if (row > 0 && row_wrapped[row - 1]) {
            row--;
            row_wrapped[row] = 0;
            column = VGA_WIDTH - 1;
            VGA_MEMORY[row * VGA_WIDTH + column] = make_vga_entry(' ');
        }
        return;
    }

    if (c == '\n') {
        row_wrapped[row] = 0;
        column = 0;
        row++;
        scroll_if_needed();
        return;
    }

    if (c == '\r') {
        column = 0;
        return;
    }

    if (c == '\t') {
        unsigned int spaces = 4 - (column % 4);

        while (spaces-- > 0) {
            console_putc_raw(' ');
        }

        return;
    }

    VGA_MEMORY[row * VGA_WIDTH + column] = make_vga_entry(c);
    column++;

    if (column >= VGA_WIDTH) {
        row_wrapped[row] = 1;
        column = 0;
        row++;
        scroll_if_needed();
    }
}

void console_putc(char c)
{
    console_putc_raw(c);
    update_cursor();
}

void console_write(const char *text)
{
    if (!text) {
        return;
    }

    while (*text != '\0') {
        console_putc_raw(*text);
        text++;
    }

    update_cursor();
}

void console_backspace(void)
{
    console_putc_raw('\b');
    update_cursor();
}

void console_initialize(void)
{
    console_clear();
}
