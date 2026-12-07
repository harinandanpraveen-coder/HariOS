#include <stdint.h>
#include "console.h"
#include "interrupts.h"
#include "pic.h"
#include "io.h"

void exception_handler(uint32_t vector, uint32_t error_code)
{
    console_write("\n\nKERNEL EXCEPTION!\n");
    uint32_t original_vector = vector;
    console_write("Exception vector: ");

    char buffer[11];
    int i = 0;

    if (vector == 0) {
        buffer[i++] = '0';
    } else {
        char temp[10];
        int j = 0;

        while (vector > 0) {
            temp[j++] = '0' + (vector % 10);
            vector /= 10;
        }

        while (j > 0) {
            buffer[i++] = temp[--j];
        }
    }

    buffer[i] = '\0';
    console_write(buffer);

    console_write("\nError code: ");

    i = 0;

    if (error_code == 0) {
        buffer[i++] = '0';
    } else {
        char temp[10];
        int j = 0;

        while (error_code > 0) {
            temp[j++] = '0' + (error_code % 10);
            error_code /= 10;
        }

        while (j > 0) {
            buffer[i++] = temp[--j];
        }
    }

    buffer[i] = '\0';
    console_write(buffer);

    if (original_vector == 3) {
        console_write("\nBreakpoint handled. Continuing kernel.\n");
        return;
    }

    console_write("\nFatal exception. System halted.");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
void irq_handler(uint32_t irq)
{
    // Acknowledge the interrupt to the PIC.
    if (irq >= 8) {
        outb(0xA0, 0x20); // Slave PIC EOI
    }

    outb(0x20, 0x20); // Master PIC EOI
}