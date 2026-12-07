#include <stdint.h>
#include "keyboard.h"
#include "arch/x86/io.h"

#define KEYBOARD_DATA_PORT   0x60
#define KEYBOARD_STATUS_PORT 0x64

static int left_shift_pressed = 0;
static int right_shift_pressed = 0;
static int extended = 0;
static int pause_bytes_remaining = 0;

static const char normal_map[128] = {
    //map without shift driver port code : char
    [0x02] = '1', [0x03] = '2', [0x04] = '3',
    [0x05] = '4', [0x06] = '5', [0x07] = '6',
    [0x08] = '7', [0x09] = '8', [0x0A] = '9',
    [0x0B] = '0',

    [0x0C] = '-', [0x0D] = '=',
    [0x0E] = '\b', [0x0F] = '\t',

    [0x10] = 'q', [0x11] = 'w', [0x12] = 'e',
    [0x13] = 'r', [0x14] = 't', [0x15] = 'y',
    [0x16] = 'u', [0x17] = 'i', [0x18] = 'o',
    [0x19] = 'p',

    [0x1A] = '[', [0x1B] = ']',
    [0x1C] = '\n',

    [0x1E] = 'a', [0x1F] = 's', [0x20] = 'd',
    [0x21] = 'f', [0x22] = 'g', [0x23] = 'h',
    [0x24] = 'j', [0x25] = 'k', [0x26] = 'l',

    [0x27] = ';', [0x28] = '\'',
    [0x29] = '`', [0x2B] = '\\',

    [0x2C] = 'z', [0x2D] = 'x', [0x2E] = 'c',
    [0x2F] = 'v', [0x30] = 'b', [0x31] = 'n',
    [0x32] = 'm',

    [0x33] = ',', [0x34] = '.', [0x35] = '/',
    [0x39] = ' '
};

static const char shift_map[128] = {
    //map w shift
    [0x02] = '!', [0x03] = '@', [0x04] = '#',
    [0x05] = '$', [0x06] = '%', [0x07] = '^',
    [0x08] = '&', [0x09] = '*', [0x0A] = '(',
    [0x0B] = ')',

    [0x0C] = '_', [0x0D] = '+',
    [0x0E] = '\b', [0x0F] = '\t',

    [0x10] = 'Q', [0x11] = 'W', [0x12] = 'E',
    [0x13] = 'R', [0x14] = 'T', [0x15] = 'Y',
    [0x16] = 'U', [0x17] = 'I', [0x18] = 'O',
    [0x19] = 'P',

    [0x1A] = '{', [0x1B] = '}',
    [0x1C] = '\n',

    [0x1E] = 'A', [0x1F] = 'S', [0x20] = 'D',
    [0x21] = 'F', [0x22] = 'G', [0x23] = 'H',
    [0x24] = 'J', [0x25] = 'K', [0x26] = 'L',

    [0x27] = ':', [0x28] = '"',
    [0x29] = '~', [0x2B] = '|',

    [0x2C] = 'Z', [0x2D] = 'X', [0x2E] = 'C',
    [0x2F] = 'V', [0x30] = 'B', [0x31] = 'N',
    [0x32] = 'M',

    [0x33] = '<', [0x34] = '>', [0x35] = '?',
    [0x39] = ' '
};

void keyboard_initialize(void)
{
    left_shift_pressed = 0;
    right_shift_pressed = 0;
    extended = 0;
    pause_bytes_remaining = 0;

    // remocve excess byte frm buffer
    for (int i = 0; i < 256; i++) {
        uint8_t status = inb(KEYBOARD_STATUS_PORT);
        if (status == 0xFF || !(status & 1)) {
            break;
        }
        (void)inb(KEYBOARD_DATA_PORT);
    }
}

char keyboard_getchar(void)
{
    while (1) {
        // Wait until the controller has a byte available.
        uint8_t status = inb(KEYBOARD_STATUS_PORT);
        if (status == 0xFF || !(status & 1)) {
            continue;
        }

        // Read the next scan code.
        uint8_t scan = inb(KEYBOARD_DATA_PORT);

        // Ignore PS/2 auxiliary (mouse) bytes.
        if (status & 0x20) {
            continue;
        }

        // Ignore the remaining bytes of the Pause key sequence.
        if (pause_bytes_remaining > 0) {
            pause_bytes_remaining--;
            continue;
        }

        // Pause key sequence starts with E1.
        if (scan == 0xE1) {
            pause_bytes_remaining = 5;
            continue;
        }

        // E0 indicates an extended key.
        // We ignore extended keys for this first version.
        if (scan == 0xE0) {
            extended = 1;
            continue;
        }

        if (extended) {
            extended = 0;
            continue;
        }

        // The highest bit indicates a key-release event.
        int released = scan & 0x80;
        uint8_t key = scan & 0x7F;

        // Track left and right Shift independently.
        if (key == 0x2A) {
            left_shift_pressed = !released;
            continue;
        }

        if (key == 0x36) {
            right_shift_pressed = !released;
            continue;
        }

        // Ignore all other key-release events.
        if (released) {
            continue;
        }

        // Translate the scan code into ASCII.
        int shift_pressed = left_shift_pressed || right_shift_pressed;
        char result = shift_pressed
            ? shift_map[key]
            : normal_map[key];

        if (result != '\0') {
            return result;
        }
    }
}