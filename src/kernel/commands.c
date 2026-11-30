#include "commands.h"
#include "stack.h"
#include "printf.h"
#include "screen.h"
#include "kernel.h"
#include "types.h"

static uint8_t input_color = VGA_WHITE;

static int  command_match(const char    *input, const char  *cmd) {
    while (*cmd && *input == *cmd) {
        input++;
        cmd++;
    }
    
    return (*cmd == '\0' && (*input == ' ' || *input == '\0'));
}

static const char *get_arguments(const char *input)
{
    while (*input && *input != ' ')
        input++;

    while (*input == ' ')
        input++;

    return input;
}

static void command_help(void) {
    printk("Available commands:\n");
    printk("  help    - Show available commands\n");
    printk("  clear   - Clear the screen\n");
    printk("  echo    - Display text\n");
    printk("  about   - Show kernel information\n");
    printk("  color   - Change input text color\n");
    printk("  version - Show kernel version\n");
    printk("  pwd     - Show current directory\n");
    printk("  stack   - Display kernel stack\n");
    printk("  reboot  - Restart the system\n");
    printk("  halt    - Halt the CPU\n");
}

static void command_clear(void)
{
    screen_clear();
}

static void command_echo(const char *text)
{
    printk("%s\n", text);
}

static void command_about(void)
{
    printk("KFS_2 - 42 Kernel Project\n");
    printk("Architecture: x86\n");
    printk("Mode: 32-bit protected mode\n");
    printk("Language: C and Assembly\n");
    printk("Bootloader: GRUB\n");
}

static void command_version(void)
{
    printk("KFS_2 v0.2.0\n");
    printk("42 Kernel\n");
    printk("Architecture: i386\n");
}

static void command_pwd(void)
{
    printk("/\n");
}

static void command_color(const char *arg)
{
    if (strcmp(arg, "green") == 0)
        input_color = VGA_LIGHT_GREEN;
    else if (strcmp(arg, "red") == 0)
        input_color = VGA_LIGHT_RED;
    else if (strcmp(arg, "cyan") == 0)
        input_color = VGA_LIGHT_CYAN;
    else if (strcmp(arg, "yellow") == 0)
        input_color = VGA_YELLOW;
    else if (strcmp(arg, "blue") == 0)
        input_color = VGA_LIGHT_BLUE;
    else if (strcmp(arg, "white") == 0 || strcmp(arg, "reset") == 0)
        input_color = VGA_WHITE;
    else
    {
        printk("Usage: color <white|green|red|cyan|yellow|blue|reset>\n");
        return;
    }

    printk("Input color changed.\n");
}

uint8_t command_get_input_color(void)
{
    return input_color;
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;

    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));

    return value;
}

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile (
        "outb %0, %1" 
        : 
        : "a"(value), "Nd"(port)
    );
}

static void command_reboot(void)
{
    // Wait until the keyboard controller is ready.
    while (inb(0x64) & 0x02)
        ;

    // Send the reset command.
    outb(0x64, 0xFE);

    // If reset fails, halt the CPU.
    for (;;)
        __asm__ volatile ("hlt");
}

static void command_halt(void)
{
    __asm__ volatile ("cli");

    for (;;)
        __asm__ volatile ("hlt");
}

void command_execute(const char *input)
{
    if (*input == '\0')
        return;

    if (command_match(input, "help"))
        command_help();
    else if (command_match(input, "clear"))
        command_clear();
    else if (command_match(input, "echo"))
        command_echo(get_arguments(input));
    else if (command_match(input, "about"))
        command_about();
    else if (command_match(input, "color"))
        command_color(get_arguments(input));
    else if (command_match(input, "version"))
        command_version();
    else if (command_match(input, "pwd"))
        command_pwd();
    else if (command_match(input, "stack"))
        stack_dump();
    else if (command_match(input, "reboot"))
        command_reboot();
    else if (command_match(input, "halt"))
        command_halt();
    else
        printk("Unknown command: %s\n", input);
}
