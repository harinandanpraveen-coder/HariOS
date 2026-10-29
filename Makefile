CROSS := i686-elf-
CC := $(CROSS)gcc
LD := $(CROSS)ld

NASM := nasm
GRUB_FILE := grub-file
GRUB_MKRESCUE := grub-mkrescue
QEMU := qemu-system-i386

BUILD := build
ISO_ROOT := $(BUILD)/isodir
KERNEL := $(BUILD)/kernel.elf
ISO := $(BUILD)/minios.iso

CFLAGS := -std=gnu11 -ffreestanding -O2 \
          -Wall -Wextra -fno-pie -fno-stack-protector \
          -fno-asynchronous-unwind-tables \
          -mno-sse -mno-mmx -msoft-float

LDFLAGS := -T linker.ld -nostdlib

.PHONY: all check iso run clean

all: $(KERNEL)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/entry.o: boot/entry.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/main.o: kernel/main.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(BUILD)/entry.o $(BUILD)/main.o linker.ld
	$(CC) -T linker.ld -ffreestanding -nostdlib \
	    -no-pie -Wl,--build-id=none \
	    -o $@ $(BUILD)/entry.o $(BUILD)/main.o

check: $(KERNEL)
	$(GRUB_FILE) --is-x86-multiboot $(KERNEL)
	$(CROSS)objdump -h $(KERNEL)
	$(CROSS)nm $(KERNEL) | grep ' _start$$'

iso: check
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(KERNEL) $(ISO_ROOT)/boot/kernel.elf
	cp grub/grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	$(GRUB_MKRESCUE) -o $(ISO) $(ISO_ROOT)

run: iso
	$(QEMU) -cdrom $(ISO) -no-reboot -no-shutdown

clean:
	rm -rf $(BUILD)/entry.o $(BUILD)/main.o \
	    $(KERNEL) $(ISO) $(ISO_ROOT)
