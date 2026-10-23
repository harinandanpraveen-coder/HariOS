# MiniOS — Project Scope

**Version:** 1.0  
**Date:** 2026-10-23  
**Project type:** Educational operating system / systems programming  
**Implementation:** Solo  
**Primary language:** C, with minimal x86 assembly

## 1. Project Overview

MiniOS is a minimal, bootable operating system designed to demonstrate fundamental operating system concepts. It will use GRUB as its bootloader and a custom freestanding C kernel that runs in a 32-bit x86 environment.

The operating system will boot in QEMU, initialize a text console, accept keyboard input, and provide a built-in command-line shell.

The project prioritizes understanding, modular implementation, and verifiable progress over feature quantity.

## 2. Objectives

1. Understand the bootloader-to-kernel handoff.
2. Learn how a freestanding C program differs from an ordinary application.
3. Implement basic kernel initialization and text output.
4. Understand basic hardware interaction through keyboard input.
5. Build a command parser and shell within the kernel.
6. Explore CPU control, memory information, and basic error handling.
7. Develop reproducible build, debugging, testing, and documentation practices.

## 3. Target Environment

- Architecture: 32-bit x86 (i686-compatible target).
- Boot protocol: Multiboot 1.
- Bootloader: GRUB.
- Kernel: Freestanding C with a small assembly entry point.
- Emulator: QEMU system emulator.
- Compiler: i686-elf GCC cross-compiler.
- Linker: Cross-toolchain linker with a custom linker script.
- Build system: GNU Make.
- Version control: Git.

The initial kernel will use the conventional 32-bit protected-mode environment established by the Multiboot-compatible boot process. Paging and user-mode isolation are not required.

## 4. In-Scope Features

### 4.1 Boot and Initialization
- Create a Multiboot-compatible kernel image.
- Load it using GRUB from a bootable ISO.
- Establish the kernel entry point and call the C initialization routine.
- Display a boot banner.

### 4.2 Console
- Display text through VGA text mode.
- Support characters, strings, newlines, and integer formatting.
- Implement screen clearing, scrolling, and basic text colors.

### 4.3 Keyboard Input
- Read input from a QEMU-emulated PS/2-compatible keyboard.
- Translate supported key scancodes into characters.
- Support Enter and Backspace.
- Buffer a command until Enter is pressed.

### 4.4 Command-Line Shell
- Display a prompt such as `minios>`.
- Parse a command and its arguments.
- Dispatch commands to their handlers.
- Handle empty input and unknown commands without crashing.

### 4.5 Built-in Commands
- `help`: List supported commands.
- `clear`: Clear the console.
- `echo <text>`: Print text.
- `about`: Display OS identity and version.
- `meminfo`: Display available, accurately sourced memory information.
- `reboot`: Request a machine restart in the supported emulator configuration.
- `halt`: Stop normal kernel execution.

### 4.6 Reliability and Documentation
- Validate command input and enforce buffer limits.
- Provide useful diagnostics for supported CPU exceptions where feasible.
- Build a repeatable ISO-generation workflow.
- Document setup, architecture, commands, limitations, and test results.

## 5. Explicitly Out of Scope

Version 1.0 will not implement:

- A custom bootloader.
- A graphical user interface or desktop.
- Filesystems or persistent user files.
- Networking or internet access.
- USB, audio, Wi-Fi, or advanced device drivers.
- Process creation, multitasking, or scheduling.
- User accounts, permissions, or security isolation.
- Virtual memory or paging-based isolation.
- A general-purpose dynamic memory allocator unless later approved.
- Running Linux programs or providing POSIX compatibility.
- Support for multiple CPU architectures.
- A full standard C library.

## 6. Constraints and Assumptions

- Development and testing occur in QEMU before any optional physical-hardware experiments.
- The kernel cannot depend on host operating system services at runtime.
- Only the required subset of C runtime functionality will be implemented.
- GRUB, the cross-compiler, and the emulator are development dependencies, not components of the custom kernel.
- Device-specific behavior will be tested against the chosen QEMU machine configuration.
- No feature will be considered complete until it has a documented test.

## 7. Definition of Done

MiniOS version 1.0 is complete when:

1. A reproducible build generates a bootable ISO.
2. GRUB successfully loads the kernel and the kernel reaches its C entry point.
3. The console displays a welcome banner and shell prompt.
4. Keyboard input, Enter, and Backspace work.
5. All seven specified commands behave according to the requirements.
6. Invalid commands and boundary-length input are handled safely.
7. Reboot and halt behavior is tested in QEMU.
8. The repository includes setup instructions, architecture documentation, and test results.
9. A demonstration records a successful boot and multiple commands.

## 8. Future Extensions

Potential future versions may investigate interrupts, a memory allocator, paging, a filesystem, timers, a custom bootloader, or basic task scheduling. These features require a separate scope decision and must not delay version 1.0.
