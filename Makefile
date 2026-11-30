CC      ?= gcc
LD      ?= ld
AS      := $(CC)
CFLAGS  := -m32 -std=gnu11 -ffreestanding -fno-builtin -fno-stack-protector \
           -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-unwind-tables -Wall -Wextra -Werror -O2 -Iinclude
ASFLAGS := -m32 -ffreestanding -fno-pic -fno-pie
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib
BUILD   := build
OBJS    := $(BUILD)/boot.o $(BUILD)/kernel.o $(BUILD)/screen.o

.PHONY: all clean iso run check-tools
all: $(BUILD)/kernel.elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: boot/boot.S | $(BUILD)
	$(AS) $(ASFLAGS) -c $< -o $@

$(BUILD)/kernel.o: kernel/kernel.c include/kernel.h include/kupos_types.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/screen.o: drivers/screen.c include/screen.h include/kupos_types.h include/kernel.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel.elf: $(OBJS) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)
	@if command -v grub-file >/dev/null 2>&1; then grub-file --is-x86-multiboot $@; else echo "NOTE: grub-file unavailable; Multiboot header not externally verified."; fi

iso: $(BUILD)/kernel.elf
	@command -v grub-mkrescue >/dev/null 2>&1 || { echo "grub-mkrescue is required for ISO creation"; exit 1; }
	mkdir -p $(BUILD)/iso/boot/grub
	cp $(BUILD)/kernel.elf $(BUILD)/iso/boot/kernel.elf
	cp grub/grub.cfg $(BUILD)/iso/boot/grub/grub.cfg
	grub-mkrescue -o $(BUILD)/KuplinovPlayOS.iso $(BUILD)/iso

run: iso
	@command -v qemu-system-i386 >/dev/null 2>&1 || { echo "qemu-system-i386 is required"; exit 1; }
	qemu-system-i386 -m 128M -cdrom $(BUILD)/KuplinovPlayOS.iso

check-tools:
	@for t in gcc ld make; do command -v $$t >/dev/null || exit 1; done
	@echo "Base build tools: OK"

clean:
	rm -rf $(BUILD)
