# KFS_2 - Kernel From Scratch

## Description

A basic 32-bit x86 kernel developed using C and NASM Assembly. The kernel is booted using GRUB through the Multiboot protocol and tested with QEMU.

KFS_2 extends the previous KFS_1 project by implementing a Global Descriptor Table (GDT) and a kernel stack inspection tool.

## Technologies

- C
- NASM Assembly
- GCC Cross-Compiler (i686-elf)
- GNU Linker
- GRUB
- QEMU
- GNU Make

## Project Objectives

- Create and initialize a Global Descriptor Table (GDT).
- Place the GDT at memory address 0x00000800.
- Define the six required segment descriptors.
- Load the GDT into the CPU.
- Implement a tool to display the kernel stack in a human-readable format.

## Implemented Features
### Global Descriptor Table (GDT)

The GDT contains seven entries:

1. Null descriptor
2. Kernel Code
3. Kernel Data
4. Kernel Stack
5. User Code
6. User Data
7. User Stack

The GDT is located at 0x00000800 and loaded using the x86 LGDT instruction.

The kernel segment registers are reloaded using the corresponding GDT selectors.

### Kernel Stack Inspection

- Reads the current ESP register.
- Displays the current stack pointer.
- Displays eight 32-bit stack values with their memory addresses.
- Uses the existing printk function for formatted output.

### Existing KFS_1 Features

- VGA text-mode screen interface.
- Cursor management and scrolling.
- Keyboard input.
- Three virtual screens.
- Screen switching using Alt + 1, Alt + 2, and Alt + 3.
- Formatted kernel output using printk.

## Architecture

- Target: i386 (32-bit x86)
- Bootloader: GRUB
- Boot protocol: Multiboot
- Languages: C and NASM Assembly
- GDT address: 0x00000800

## Build

Build a bootable ISO:

```bash
make
```

Run the kernel using QEMU:

```bash
make run
```

Clean generated build files:

```bash
make clean
make fclean
```

## Shortcuts

- `Alt + 1`: Main Terminal screen
- `Alt + 2`: Second Terminal screen
- `Alt + 3`: Third Terminal screen

## Output

The final bootable ISO is available at:

`kfs_2.iso`
