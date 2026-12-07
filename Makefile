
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
          -mno-sse -mno-mmx -msoft-float \
          -Iinclude -I.

LDFLAGS := -T linker.ld -nostdlib -no-pie -Wl,--build-id=none

OBJS := $(BUILD)/entry.o \
        $(BUILD)/gdt.o \
        $(BUILD)/gdt_flush.o \
        $(BUILD)/main.o \
		$(BUILD)/shell.o \
        $(BUILD)/console.o \
        $(BUILD)/keyboard.o \
        $(BUILD)/idt.o \
        $(BUILD)/idt_load.o \
        $(BUILD)/interrupts.o \
        $(BUILD)/interrupts_asm.o \
        $(BUILD)/pic.o

.PHONY: all check iso run clean

all: $(KERNEL)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/entry.o: boot/entry.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/main.o: kernel/main.c include/console.h include/keyboard.h include/shell.h arch/x86/gdt.h arch/x86/idt.h arch/x86/pic.h arch/x86/io.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/shell.o: kernel/shell.c include/shell.h include/console.h include/keyboard.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/console.o: kernel/console.c include/console.h arch/x86/io.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/keyboard.o: drivers/keyboard.c include/keyboard.h arch/x86/io.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@


$(BUILD)/gdt.o: arch/x86/gdt.c arch/x86/gdt.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/gdt_flush.o: arch/x86/gdt_flush.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/idt.o: arch/x86/idt.c arch/x86/idt.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/idt_load.o: arch/x86/idt_load.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@

$(BUILD)/interrupts.o: arch/x86/interrupts.c arch/x86/interrupts.h include/console.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/interrupts_asm.o: arch/x86/interrupts.asm | $(BUILD)
	$(NASM) -f elf32 $< -o $@
	
$(BUILD)/pic.o: arch/x86/pic.c arch/x86/pic.h arch/x86/io.h | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(OBJS)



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
	rm -rf $(BUILD)
