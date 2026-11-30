#include "stack.h"
#include "printf.h"
#include "types.h"

void    stack_dump(void) {
    uint32_t esp;
    uint32_t *stack;
    uint32_t i;

    // Read the current ESP register
    __asm__ volatile (
        "movl %%esp, %0" 
        : "=r"(esp)
    );

    // Treat ESP as the beginning of the stack data to display
    stack = (uint32_t *)esp;

    printk("\n=======  Kernel Stack  =======\n");
    printk("\n    ESP: 0x%x\n", esp);
    for (i = 0; i < 8; i++)
        printk("    [0x%x] = 0x%x\n", (uint32_t)&stack[i], stack[i]);
    
    printk("\n==============================\n");
}