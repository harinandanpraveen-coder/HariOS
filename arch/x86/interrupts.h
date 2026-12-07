#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

void exception_handler(uint32_t vector, uint32_t error_code);
void irq_handler(uint32_t irq);

#endif