CC				= i686-elf-gcc
AS				= nasm
LD				= i686-elf-ld
GRUB			= grub-mkrescue
QEMU			= qemu-system-i386

GRUBFLAGS	= --locales="" --themes="" --fonts="" \
						--install-modules="normal multiboot" --compress=xz

ISO_DIR		= iso
SRC_DIR		= src
BUILD			= build
GRUBCONF	= $(ISO_DIR)/boot/grub/grub.cfg
NAME			= $(BUILD)/kfs_2.iso
INC_DIR		= $(SRC_DIR)/includes
KERNEL		= $(BUILD)/kernel.elf

LDFLAGS 	= -T linker.ld -nostdlib
ASFLAGS		= -f elf32
CFLAGS		= -m32 -ffreestanding -fno-stack-protector -fno-pic \
						-fno-builtin -nostdlib -nodefaultlibs -Werror -Wall -Wextra -I$(INC_DIR)

INCLUDES	= $(wildcard $(INC_DIR)/*.h)
SRC_C			= $(wildcard src/kernel/*.c)
SRC_S			= $(wildcard src/boot/*.asm)

OBJS			= $(SRC_C:$(SRC_DIR)/%.c=$(BUILD)/%.o) \
						$(SRC_S:$(SRC_DIR)/%.asm=$(BUILD)/%.o)

all: $(NAME)

$(NAME): $(KERNEL) $(GRUBCONF)
	$(GRUB) -o $(NAME) $(GRUBFLAGS) $(ISO_DIR)
	cp $(NAME) kfs_2.iso

$(BUILD)/%.o: $(SRC_DIR)/%.c $(INCLUDES)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: $(SRC_DIR)/%.asm $(INCLUDES)
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)
	@mkdir -p $(ISO_DIR)/boot
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf

run: $(NAME)
	$(QEMU) -cdrom $(NAME) -m 128M

clean:
	rm -rf $(OBJS)
	rm -f $(ISO_DIR)/boot/kernel.elf

fclean: clean
	rm -rf $(BUILD)

re: fclean all

.PHONY: all re fclean run clean
