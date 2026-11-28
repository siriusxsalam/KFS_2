#include "gdt.h"
#include "types.h"

#define GDT_ADDRESS     0x00000800
#define GDT_ENTRY_COUNT 7

typedef struct __attribute__((packed)) {
    u16 limit_low;
    u16 base_low;
    u8  base_middle;
    u8  access;
    u8  granularity;
    u8  base_high;
}   gdt_entry_t;

typedef struct __attribute__((packed)) {
    u16 limit;
    u32 base;
}   gdt_pointer_t;

static gdt_pointer_t    gdt_pointer;
extern void gdt_flush(const gdt_pointer_t   *pointer);
static __attribute__((noinline))
void gdt_set_entry(u32 index, u8 access, u8 flags)
{
    u32 base = 0;
    u32 limit = 0xFFFFF;

    // Calculate the exact memory address of this descriptor.
    u32 entry_address = GDT_ADDRESS + index * sizeof(gdt_entry_t);

    // Access the descriptor directly at that address.
    volatile gdt_entry_t *entry =
        (volatile gdt_entry_t *)entry_address;

    entry->limit_low = (u16)(limit & 0xFFFF);
    entry->base_low = (u16)(base & 0xFFFF);
    entry->base_middle = (u8)((base >> 16) & 0xFF);
    entry->access = access;
    entry->granularity =
        (u8)(((limit >> 16) & 0x0F) | flags);
    entry->base_high = (u8)((base >> 24) & 0xFF);
}

void    gdt_init(void) {
    // Entry 0: Null descriptor
    gdt_set_entry(0, 0x00, 0x00);

    // Kernel descriptor: Ring 0
    gdt_set_entry(1, 0x9A, 0xC0); // Kernel Code
    gdt_set_entry(2, 0x92, 0xC0); // Kernel Data
    gdt_set_entry(3, 0x92, 0xC0); // Kernel Stack
    
    // User descriptor: Ring 3
    gdt_set_entry(4, 0xFA, 0xC0); // User Code
    gdt_set_entry(5, 0xF2, 0xC0); // User Data
    gdt_set_entry(6, 0xF2, 0xC0); // User Stack

    gdt_pointer.limit   = sizeof(gdt_entry_t) * GDT_ENTRY_COUNT - 1;
    gdt_pointer.base    = GDT_ADDRESS;

    gdt_flush(&gdt_pointer);
}
