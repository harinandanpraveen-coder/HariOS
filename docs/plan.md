# MiniOS — Repository and Development Plan

## 1. Repository Layout

```text
minios/
├── boot/
│   └── entry.asm
├── arch/
│   └── x86/
│       ├── io.h
│       ├── cpu.c
│       └── cpu.h
├── kernel/
│   ├── main.c
│   ├── console.c
│   ├── console.h
│   ├── memory_info.c
│   └── memory_info.h
├── drivers/
│   ├── keyboard.c
│   └── keyboard.h
├── shell/
│   ├── shell.c
│   ├── shell.h
│   ├── parser.c
│   ├── parser.h
│   ├── commands.c
│   └── commands.h
├── lib/
│   ├── string.c
│   ├── string.h
│   ├── format.c
│   └── format.h
├── include/
│   └── kernel.h
├── grub/
│   └── grub.cfg
├── tests/
│   ├── manual_test_plan.md
│   └── test_results.md
├── docs/
│   ├── scope.md
│   ├── requirements.md
│   ├── architecture.md
│   └── setup.md
├── build/
│   └── .gitkeep
├── linker.ld
├── Makefile
├── .gitignore
└── README.md
```

This is the planned target structure, not a list of files that must all exist on Day 1. Files will be introduced when their corresponding subsystem is implemented.

## 2. Module Responsibilities

- `boot/entry.asm`: Minimal assembly entry point, initial stack setup, and transfer to the C kernel.
- `arch/x86/`: CPU-specific operations, port I/O, and later low-level diagnostics.
- `kernel/main.c`: Kernel initialization and startup sequence.
- `kernel/console.c`: Text output, scrolling, colors, and screen clearing.
- `kernel/memory_info.c`: Safe access to supported boot memory information.
- `drivers/keyboard.c`: Keyboard input and scancode translation.
- `shell/parser.c`: Command tokenization and argument handling.
- `shell/shell.c`: Prompt, input loop, and command dispatch.
- `shell/commands.c`: Implementations of built-in commands.
- `lib/`: Minimal string and formatting utilities needed by the kernel.
- `grub/grub.cfg`: GRUB menu entry for loading the kernel.
- `linker.ld`: Kernel memory layout and required sections.
- `Makefile`: Compilation, linking, ISO generation, QEMU launch, and cleanup.
- `tests/`: Verification procedures and observed test results.
- `docs/`: Scope, requirements, architecture, and setup documentation.

## 3. Interface Rules

1. Shell code shall use console functions rather than directly writing to video memory.
2. Command handlers shall not duplicate command parsing logic.
3. Hardware-specific instructions shall remain in architecture or driver modules.
4. Shared interfaces shall be declared in header files.
5. Kernel code shall not accidentally link against host operating system libraries.
6. Generated binaries, object files, ISO images, and temporary files shall not be committed.
7. Any architectural change must be documented before implementation.

## 4. Build Target Plan

The Makefile will eventually expose these targets:

- `make`: Compile and link the kernel.
- `make iso`: Generate a bootable ISO.
- `make run`: Launch MiniOS in QEMU.
- `make clean`: Remove generated build artifacts.
- `make check`: Perform available build and static checks.

The exact commands and tool paths will be finalized after the Day 1 environment checks.

## 5. Git Strategy

- `main`: Last known stable version.
- `feat/boot`: Bootloader integration and kernel entry.
- `feat/console`: Console output.
- `feat/keyboard`: Keyboard input.
- `feat/shell`: Command-line interface.
- `feat/commands`: Built-in commands.
- `docs/*`: Documentation updates.

For a solo project, branches are optional. Small, descriptive commits and frequent verification are more important than maintaining many branches.

Suggested commit sequence:

1. `docs: finalize project scope and requirements`
2. `chore: document development environment`
3. `feat: add bootable kernel entry`
4. `feat: implement text console`
5. `feat: add keyboard input`
6. `feat: implement shell parser and dispatch`
7. `feat: add built-in commands`
8. `test: document MVP acceptance results`

Only use a commit message when the corresponding work has actually been completed and verified.
