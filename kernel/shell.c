
#include <stdint.h>
#include "shell.h"
#include "console.h"
#include "keyboard.h"

#define COMMAND_BUFFER_SIZE 128

static char command_buffer[COMMAND_BUFFER_SIZE];

static int string_compare(const char *a, const char *b)
{
    while (*a && *b) {
        if (*a != *b) {
            return 0;
        }

        a++;
        b++;
    }

    return *a == '\0' && *b == '\0';
}

static void print_prompt(void)
{
    console_write("HariOS> ");
}



static void skip_spaces(char **p)
{
    while (**p == ' ') {
        (*p)++;
    }
}

static int parse_number(char **p, int32_t *number)
{
    skip_spaces(p);

    int sign = 1;

    if (**p == '-') {
        sign = -1;
        (*p)++;
    } else if (**p == '+') {
        (*p)++;
    }

    if (**p < '0' || **p > '9') {
        return 0;
    }

    int64_t value = 0;

    while (**p >= '0' && **p <= '9') {
        value = value * 10 + (**p - '0');

        if (value > 2147483648LL) {
            return 0;
        }

        (*p)++;
    }

    if (sign == 1 && value > 2147483647LL) {
        return 0;
    }

    *number = (int32_t)(sign * value);
    return 1;
}

static void print_number(int64_t number)
{
    char buffer[24];
    int i = 0;

    if (number < 0) {
        console_putc('-');
        number = -number;
    }

    if (number == 0) {
        console_putc('0');
        return;
    }

    while (number > 0) {
        buffer[i++] = '0' + (number % 10);
        number /= 10;
    }

    while (i > 0) {
        console_putc(buffer[--i]);
    }
}

static void compute_expression(char *args)
{
    int32_t a, b;
    char *p = args;

    if (!parse_number(&p, &a)) {
        console_write("Invalid first number.\n");
        return;
    }

    skip_spaces(&p);

    char op = *p;

    if (op != '+' && op != '-' && op != '*' && op != '/') {
        console_write("Invalid operator. Use +, -, * or /.\n");
        return;
    }

    p++;

    if (!parse_number(&p, &b)) {
        console_write("Invalid second number.\n");
        return;
    }

    skip_spaces(&p);

    if (*p != '\0') {
        console_write("Invalid expression.\n");
        return;
    }

    int64_t result;

    switch (op) {
        case '+':
            result = (int64_t)a + b;
            break;

        case '-':
            result = (int64_t)a - b;
            break;

        case '*':
            result = (int64_t)a * b;
            break;

        case '/':
            if (b == 0) {
                console_write("Error: Division by zero.\n");
                return;
            }

            result = a / b;
            break;

        default:
            return;
    }

    console_write("Result: ");
    print_number(result);
    console_putc('\n');
}



static void execute_command(char *input)
{
    // Ignore leading spaces.
    while (*input == ' ') {
        input++;
    }

    if (*input == '\0') {
        return;
    }

    // Separate command from arguments.
    char *args = input;

    while (*args && *args != ' ') {
        args++;
    }

    if (*args) {
        *args = '\0';
        args++;

        while (*args == ' ') {
            args++;
        }
    }

    if (string_compare(input, "help")) {
        console_write("Available commands:\n");
        console_write("  help      - lists commands\n");
        console_write("  clear     - clears the screen\n");
        console_write("  about     - know more about HariOS\n");
        //console_write("  version   - Kernel version\n");
        console_write("  echo      - re-prints text from cmd \n");
        console_write("  shutdown  - it does what it says\n");
        console_write("  draw      - it Draws...\n");
        console_write("  compute   - does math\n");
    }
    else if (string_compare(input, "clear")) {
        console_clear();
    }
    else if (string_compare(input, "about")) {
        console_write("C programming project(An attempt was made) :) \n");
        console_write("32-bit x86 C kernel.\n Incluces the following:\nkeyboard driver\nbasic commands\nexception handling both software and hardware\n");
    }
    else if (string_compare(input, "version")) {
        console_write("HariOSv0.1\n");
    }
    else if (string_compare(input, "compute")) {
    compute_expression(args);
    }
    else if (string_compare(input, "draw")) {
    console_write("   *****   \n");
    console_write(" *       * \n");
    console_write("*  O   O  *\n");
    console_write("*    ^    *\n");
    console_write("*  \\___/  *\n");
    console_write(" *       * \n");
    console_write("   *****   \n");
}
    else if (string_compare(input, "echo")) {
        console_write(args);
        console_putc('\n');
    }
    else if (string_compare(input, "shutdown")) {
        console_write("HariOS halted,, see you next time....\n");

        for (;;) {
            __asm__ volatile ("cli; hlt");
        }
    }
    else {
        console_write("Unknown command: ");
        console_write(input);
        console_putc('\n');
    }
}

void shell_run(void)
{
    uint32_t length = 0;

    console_write("\nWelcome to HariOSv0.1\n");
    console_write("Type 'help' to see available commands.\n\n");

    print_prompt();

    while (1) {
        char c = keyboard_getchar();

        if (c == '\n') {
            console_putc('\n');

            command_buffer[length] = '\0';
            execute_command(command_buffer);

            length = 0;
            print_prompt();
        }
        else if (c == '\b') {
            if (length > 0) {
                length--;
                command_buffer[length] = '\0';
                console_backspace();
            }
        }
        else if (c == '\t') {
            // Ignore tabs for now.
        }
        else if (length < COMMAND_BUFFER_SIZE - 1) {
            command_buffer[length++] = c;
            console_putc(c);
        }
    }
}
