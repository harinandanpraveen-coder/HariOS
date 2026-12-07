#include <stdint.h>
#include "console.h"
#include "interrupts.h"

void exception_handler(uint32_t vector, uint32_t error_code)
{
    console_write("\n\nKERNEL EXCEPTION!\n");

    console_write("Exception vector: ");

    /* Print vector number in decimal. */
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

    console_write("\nSystem halted.");

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}