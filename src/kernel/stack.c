#include "stack.h"
#include "printf.h"
#include "types.h"

void    stack_dump(void) {
    u32 esp;
    u32 *stack;
    u32 i;

    // Read the current ESP register
    __asm__ volatile ("movl %%esp, %0" : "=r"(esp));

    // Treat ESP as the beginning of the stack data to display
    stack = (u32 *)esp;

    printk("\n=======  Kernel Stack  =======\n");
    printk("\n    ESP: 0x%x\n", esp);
    
    for (i = 0; i < 8; i++)
        printk("    [0x%x] = 0x%x\n", (u32)&stack[i], stack[i]);
    
    printk("\n==============================\n");
}