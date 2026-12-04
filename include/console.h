
#ifndef CONSOLE_H
#define CONSOLE_H

void console_initialize(void);
void console_clear(void);
void console_putc(char c);
void console_write(const char *text);
void console_backspace(void);
#endif
