#include "screen.h"
#include "keyboard.h"
#include "printf.h"
#include "gdt.h"
#include "stack.h"
#include "commands.h"

#define INPUT_MAX 128

static void initialize_screens(void) {
    screen_clear();

    // Screen 2:
    screen_switch(SECOND_SCREEN);
    screen_clear();
    screen_set_color(VGA_LIGHT_CYAN, VGA_BLACK);
    printk("[Second screen]\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);
    
    // Screen 3:
    screen_switch(THIRD_SCREEN);
    screen_clear();
    screen_set_color(VGA_YELLOW, VGA_BLACK);
    printk("[Third screen]\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);

    // Return to the original terminal
    screen_switch(SCREEN_TERMINAL);
}

static void terminal_prompt(void) {
    screen_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    printk("> ");

    screen_set_color(command_get_input_color(), VGA_BLACK);
}

void kernel_main(void) {

    char input[INPUT_MAX];
    unsigned int input_length = 0;

    // Initialize the Global Descriptor Table
    gdt_init();

    // Initialize virtual screens
    initialize_screens();

    // Display kernel information
    screen_set_color(VGA_LIGHT_GREEN, VGA_BLACK);
    printk("42\n");
    screen_set_color(VGA_LIGHT_GRAY, VGA_BLACK);

    // Display the kernel stack
    stack_dump();

    printk("\nType 'help' to see available commands.\n");

    terminal_prompt();

    while (1) {
        int character = keyboard_getchar();

        // Handle virtual screen shortcuts
        if (character == KEY_SCREEN_1) {
            screen_switch(SCREEN_TERMINAL);
            continue;
        }
        
        if (character == KEY_SCREEN_2) {
            screen_switch(SECOND_SCREEN);
            continue;
        }
        
        if (character == KEY_SCREEN_3) {
            screen_switch(THIRD_SCREEN);
            continue;
        }

        // Handle Backspace
        if (character == '\b') {
            if (input_length > 0) {
                input_length--;
                input[input_length] = '\0';

                screen_set_color(command_get_input_color(), VGA_BLACK);
                screen_write_char('\b');
            }
            continue;
        }

        // Handle Enter
        if (character == '\n') {
            input[input_length] = '\0';
            screen_write_char('\n');

            command_execute(input);

            input_length = 0;
            input[0] = '\0';

            terminal_prompt();
            continue;
        }

        // Handle normal characters
        if (character > 0 && character <= 255) {
            if (input_length >= INPUT_MAX - 1)
                continue;

            input[input_length++] = (char)character;
            input[input_length] = '\0';

            screen_set_color(command_get_input_color(), VGA_BLACK);
            screen_write_char((char)character);
        }
    }
}
