# MiniOS — Boot Flow and Kernel Startup

**Version:** 1.0  
**Status:** Design phase  
**Architecture:** 32-bit x86  
**Boot protocol:** Multiboot 1

## 1. Purpose

This document defines the boot sequence and responsibilities of each component from machine startup to the MiniOS command-line shell.

No kernel implementation code is introduced in this phase.

## 2. Boot Sequence

### Stage 1 — Virtual Machine Startup

QEMU emulates a PC and begins the configured boot process using the MiniOS ISO.

### Stage 2 — GRUB Initialization

GRUB starts from the ISO, reads its configuration, locates the kernel image, and loads it according to the Multiboot 1 protocol.

### Stage 3 — Multiboot Handoff

GRUB transfers control to the kernel entry point when the kernel image satisfies the boot protocol requirements.

The kernel entry code must account for the initial CPU state and use bootloader-provided information according to the Multiboot 1 specification.

### Stage 4 — Assembly Entry

The assembly entry point performs the minimum setup required before entering C:

- Establish a valid kernel stack.
- Preserve any required boot information.
- Satisfy the calling convention expected by the C compiler.
- Transfer control to the C kernel initialization routine.
- Avoid relying on an initialized C runtime.

### Stage 5 — C Kernel Initialization

The C initialization routine initializes kernel services in a defined order.

The first milestone requires a working console and a visible startup message. Keyboard input and the shell will be introduced later.

### Stage 6 — Shell Startup

After the console and keyboard input are ready, the kernel starts the shell loop.

The shell displays a prompt, collects input, parses commands, executes built-in handlers, and returns to the prompt.

## 3. Component Responsibilities

| Component | Responsibility |
|---|---|
| QEMU | Emulate the target PC |
| GRUB | Load the kernel image |
| Multiboot 1 | Define the bootloader/kernel contract |
| Assembly entry | Establish the initial C execution environment |
| Linker script | Define the kernel memory layout |
| C kernel | Initialize services and control startup |
| Console | Display kernel and shell output |
| Keyboard driver | Supply supported keyboard input |
| Shell | Parse and dispatch commands |

## 4. Boot Protocol Requirements

The kernel image must satisfy the Multiboot 1 specification, including header fields and header placement requirements.

The entry code must not assume that GRUB has initialized a normal C runtime or supplied a stack suitable for our compiled C code.

The implementation must follow the documented Multiboot 1 register contract and preserve relevant boot information before it is overwritten.

The kernel must not depend on host operating system services after boot.

## 5. Assembly-to-C Interface

The assembly entry point transfers control to a dedicated C initialization function.

Before making the call, assembly must establish the stack and satisfy the compiler's calling convention requirements.

Any required bootloader information must be preserved or passed through an explicitly documented interface.

The exact function signature and register-preservation mechanism will be finalized during implementation.

## 6. Kernel Initialization Order

The intended initialization sequence is:

1. Enter the C kernel.
2. Initialize the console.
3. Display the startup banner.
4. Initialize keyboard input.
5. Initialize the shell.
6. Enter the command-processing loop.

The first boot milestone stops after console initialization and startup output. Keyboard and shell initialization will be added incrementally.

## 7. Failure and Debugging Strategy

If GRUB cannot load the kernel, verify the ISO configuration, kernel format, Multiboot header, and linker output.

If the kernel starts but displays nothing, inspect the entry point, stack setup, linker layout, and console initialization.

Use QEMU debugging facilities and serial diagnostics where appropriate to distinguish boot failures from display failures.

## 8. Acceptance Criteria

- The complete boot sequence is documented.
- The responsibilities of GRUB, assembly, the linker, and C are separated.
- The Multiboot 1 contract is identified as an implementation dependency.
- The assembly-to-C handoff requirements are explicit.
- The initialization sequence is defined.
- No kernel implementation code is introduced as part of this design task.

## 9. References to Verify Before Implementation

- GNU GRUB Multiboot documentation.
- The Multiboot Specification, version 1.
- GCC documentation on freestanding compilation.
- GNU linker documentation for linker scripts.
