section .text

global gdt_flush

gdt_flush:
    mov eax, [esp + 4]


    ; ==================================
    ; Load the GDT into the CPU
    ; ==================================
    lgdt [eax]

    ; ==================================
    ; Reload kernel data segments
    ; ==================================
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; ==================================
    ; Load the kernel stack segment
    ; ==================================
    mov ax, 0x18
    mov ss, ax

    ; ==================================
    ; Reload the code segment
    ; ==================================
    jmp 0x08:.reload_cs

.reload_cs:
    ret
    