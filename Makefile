CC      = gcc
AS      = as
LD      = ld
NASM    = nasm

BUILD   = build
TARGET  = $(BUILD)/myos.bin

# Every .c, .s, and .asm file under src/, and every folder under src/ (for headers)
C_SRCS   = $(shell find src -name '*.c')
S_SRCS   = $(shell find src -name '*.s')
ASM_SRCS = $(shell find src -name '*.asm')
SRC_DIRS = $(shell find src -type d)
INCLUDES = $(addprefix -I,$(SRC_DIRS))

# Objects go flat into build/ (so don't name two files the same in different folders)
C_OBJS   = $(addprefix $(BUILD)/,$(notdir $(C_SRCS:.c=.o)))
S_OBJS   = $(addprefix $(BUILD)/,$(notdir $(S_SRCS:.s=.o)))
ASM_OBJS = $(addprefix $(BUILD)/,$(notdir $(ASM_SRCS:.asm=.o)))
OBJS     = $(C_OBJS) $(S_OBJS) $(ASM_OBJS)

CFLAGS  = -m32 -U__linux__ -std=gnu99 -ffreestanding -O2 -Wall -Wextra -fno-pie $(INCLUDES) -MMD -MP
ASFLAGS = --32
LDFLAGS = -m elf_i386 -T src/kernel/linker.ld

# Tell make where to look for sources when building build/%.o
vpath %.c   $(SRC_DIRS)
vpath %.s   $(SRC_DIRS)
vpath %.asm $(SRC_DIRS)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD)/%.o: %.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s | $(BUILD)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/%.o: %.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD):
	mkdir -p $(BUILD)

run: $(TARGET)
	qemu-system-i386 -kernel $(TARGET)

clean:
	rm -rf $(BUILD)

-include $(C_OBJS:.o=.d)

.PHONY: all run clean


ISO = $(BUILD)/SatemOS.iso

iso: $(TARGET)
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(TARGET) $(BUILD)/iso/boot/myos.bin
	cp src/boot/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) $(BUILD)/iso

