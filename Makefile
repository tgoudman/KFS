NAME     := kernel.bin
ISO      := kfs.iso

AS       := nasm
CC       := gcc
LD       := ld

ASFLAGS  := -f elf32
CFLAGS   := -m32 -ffreestanding -fno-builtin -fno-stack-protector -fno-pie \
	-nostdlib -nodefaultlibs -Wall -Wextra -Iinclude -MMD -MP
LDFLAGS  := -m elf_i386 -T linker.ld -nostdlib --no-warn-rwx-segments

SRC_DIR  := src
OBJ_DIR  := build

ASM_SRC  := $(wildcard $(SRC_DIR)/*.asm)
C_SRC    := $(wildcard $(SRC_DIR)/*.c)
OBJS     := $(ASM_SRC:$(SRC_DIR)/%.asm=$(OBJ_DIR)/%.asm.o) \
	$(C_SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.c.o)
DEPS     := $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(OBJ_DIR)/%.asm.o: $(SRC_DIR)/%.asm
	@mkdir -p $(OBJ_DIR)
	$(AS) $(ASFLAGS) $< -o $@

$(OBJ_DIR)/%.c.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(ISO): $(NAME) grub.cfg
	mkdir -p iso/boot/grub
	cp $(NAME) iso/boot/$(NAME)
	cp grub.cfg iso/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) iso

run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -display gtk

check-header: $(NAME)
	grub-file --is-x86-multiboot $(NAME) && echo "Multiboot OK"

clean:
	rm -rf $(OBJ_DIR) iso

fclean: clean
	rm -f $(NAME) $(ISO)

re: fclean all

-include $(DEPS)

.PHONY: all run check-header clean fclean re