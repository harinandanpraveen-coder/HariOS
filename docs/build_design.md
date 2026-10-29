# MiniOS — Build System Design

**Version:** 1.0  
**Build system:** GNU Make  
**Target:** 32-bit x86 kernel ELF and bootable ISO

## 1. Purpose

Define the build stages and tool responsibilities before implementing the Makefile.

## 2. Tool Responsibilities

- `i686-elf-gcc`: Compile freestanding C source files for the target architecture.
- `nasm`: Assemble the x86 entry source into the required object format.
- `i686-elf-ld` or the cross-toolchain linker: Link kernel object files according to `linker.ld`.
- `grub-file`: Check whether the kernel is recognized as a Multiboot-compatible image.
- `grub-mkrescue`: Generate the bootable ISO from the staging directory.
- `xorriso`: Support ISO image creation through the GRUB tooling.
- `qemu-system-i386`: Run the resulting ISO in an emulated PC.
- `make`: Automate the process.

The actual executable names and tool paths must match the installed environment.

## 3. Build Stages

### Stage A — Compilation

Compile each C source file in freestanding mode for the selected 32-bit target.

The build must not assume the availability of the host operating system's headers, startup files, or C runtime.

Architecture-specific flags and compiler options will be documented in the Makefile.

### Stage B — Assembly

Assemble the entry-point source into an object file compatible with the linker.

The entry point and object format must match the selected ELF target.

### Stage C — Linking

Link the object files using the custom linker script.

The output will be a kernel ELF executable. Its architecture, entry symbol, section layout, and Multiboot header will be inspected before packaging.

### Stage D — Validation

Run available format and Multiboot checks against the kernel.

A successful compiler or linker exit status alone does not prove that GRUB can boot the kernel.

### Stage E — ISO Generation

Create a staging directory containing the kernel ELF and GRUB configuration.

Generate an ISO with GRUB tooling and verify that the expected files are present.

### Stage F — Runtime Testing

Launch the ISO using QEMU.

The initial milestone is to reach the C kernel entry point and display a startup message. Additional features will be tested in later milestones.

## 4. Planned Make Targets

- `make`: Build the kernel ELF.
- `make check`: Run available format and Multiboot checks.
- `make iso`: Generate the bootable ISO.
- `make run`: Launch MiniOS in QEMU.
- `make clean`: Remove generated artifacts.

Targets will be added incrementally and must report failures rather than silently continuing.

## 5. Artifact Management

Generated object files, ELF binaries, ISO images, and temporary staging files will reside under `build/`.

Generated artifacts must not be committed to Git unless a later project requirement explicitly calls for a release artifact.

The source files, configuration, scripts, and documentation required to reproduce the build will be version-controlled.

## 6. Reproducibility

The README and setup documentation will specify required tools and the commands used to build and run the OS.

The build must fail clearly if a required compiler, assembler, linker, GRUB utility, or ISO-generation dependency is unavailable.

## 7. Initial Build Acceptance Criteria

- All source objects target the intended 32-bit architecture.
- The linker produces the expected kernel ELF file.
- The Multiboot header passes the available validation checks.
- The ISO contains the kernel and correct GRUB configuration.
- QEMU can launch the ISO.
- Build and cleanup commands work as documented.

The bootable-kernel acceptance test will be completed after the first implementation milestone, not during this documentation-only phase.
