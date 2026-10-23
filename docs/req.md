# MiniOS — Functional and Non-Functional Requirements

**Version:** 1.0  
**Status:** Baseline specification

## 1. Functional Requirements

### Boot and Kernel Initialization

**FR-01 — Bootable image**  
The build system shall generate an ISO that can be booted by GRUB in the supported QEMU configuration.

**FR-02 — Kernel handoff**  
The kernel shall provide a valid Multiboot 1 header and a compatible entry point. The entry code shall transfer control to the C kernel initialization routine.

**FR-03 — Initialization banner**  
The kernel shall initialize the console and display the MiniOS name and version before starting the shell.

### Console

**FR-04 — Text output**  
The kernel shall provide functions to display characters and strings on the console.

**FR-05 — Formatting**  
The kernel shall support newline handling and basic integer formatting without relying on the host operating system's C library.

**FR-06 — Screen management**  
The console shall support clearing the screen, scrolling when required, and a limited set of text colors.

### Keyboard and Shell

**FR-07 — Keyboard input**  
The kernel shall receive supported keyboard input through the configured PS/2-compatible interface and translate supported scancodes into characters.

**FR-08 — Input editing**  
The shell shall support printable character entry, Enter, and Backspace.

**FR-09 — Input buffering**  
The shell shall store commands in a fixed-size buffer, reject or safely handle excess input, and terminate commands correctly.

**FR-10 — Prompt**  
The shell shall display `minios>` or an equivalent documented prompt whenever it is ready to accept a command.

**FR-11 — Command parsing**  
The shell shall identify a command name and its arguments, separating tokens according to the documented parsing rules.

**FR-12 — Command dispatch**  
The shell shall invoke the appropriate handler for each recognized built-in command and return to the prompt when the handler completes.

**FR-13 — Unknown and empty commands**  
The shell shall handle unknown commands with a clear error message. Empty input shall not crash the kernel or invoke an invalid handler.

### Built-in Commands

**FR-14 — Help**  
`help` shall list the supported commands and their purpose.

**FR-15 — Clear**  
`clear` shall clear the console and leave the shell ready for further input.

**FR-16 — Echo**  
`echo <text>` shall print the supplied text. An invocation without text shall behave consistently with the documented specification.

**FR-17 — About**  
`about` shall display the operating system name, version, architecture, and relevant build information where available.

**FR-18 — Memory information**  
`meminfo` shall report only memory values supported by valid bootloader information or implemented memory-management facilities. Unavailable values shall be identified as unavailable.

**FR-19 — Reboot**  
`reboot` shall attempt a restart using a documented, supported mechanism. Failure to restart shall not be silently reported as success.

**FR-20 — Halt**  
`halt` shall stop normal kernel execution and leave the virtual machine halted or idle according to the supported platform behavior.

### Diagnostics and Build

**FR-21 — Error diagnostics**  
Where implemented, kernel exception handlers shall provide useful diagnostics for supported CPU exceptions.

**FR-22 — Build automation**  
The build system shall expose documented targets for compiling, linking, generating the ISO, launching QEMU, and cleaning generated artifacts.

**FR-23 — Test documentation**  
The repository shall document test cases and their actual outcomes.

## 2. Non-Functional Requirements

**NFR-01 — Freestanding execution**  
The kernel shall not depend on a host operating system or host C runtime for execution after boot.

**NFR-02 — Modularity**  
Console operations, keyboard input, shell parsing, command handlers, and architecture-specific operations shall be separated into appropriate modules.

**NFR-03 — Reproducibility**  
A developer with the documented prerequisites shall be able to build the ISO using the repository's documented commands.

**NFR-04 — Input safety**  
Command input shall use bounded buffers. The implementation shall avoid buffer overflows and invalid memory accesses caused by malformed or oversized commands.

**NFR-05 — Error handling**  
Unsupported commands and ordinary invalid input shall not crash the shell.

**NFR-06 — Testability**  
Each completed subsystem shall have explicit verification steps. The boot process, console, input, shell, and commands shall be tested separately where possible.

**NFR-07 — Portability within scope**  
The implementation shall target the documented 32-bit x86 and QEMU configuration. Compatibility with other architectures or emulators is not required.

**NFR-08 — Maintainability**  
Source files, functions, and interfaces shall use consistent naming, clear responsibilities, and appropriate comments explaining non-obvious low-level operations.

**NFR-09 — Documentation**  
The README shall describe prerequisites, build and run instructions, commands, limitations, and known issues.

**NFR-10 — Incremental stability**  
Each milestone shall leave the project in a buildable state wherever practical. Changes shall be committed to Git after successful verification.

## 3. Acceptance Test Plan

| Test ID | Requirement | Acceptance condition |
|---|---|---|
| AT-01 | FR-01, FR-02 | GRUB loads the kernel and execution reaches C initialization |
| AT-02 | FR-03–FR-06 | Banner and console functions display correctly |
| AT-03 | FR-07–FR-09 | Typing, Enter, Backspace, and input bounds work |
| AT-04 | FR-10–FR-13 | Prompt, parsing, dispatch, and error handling work |
| AT-05 | FR-14–FR-18 | Five informational and console commands behave as specified |
| AT-06 | FR-19–FR-20 | Reboot and halt are verified in QEMU |
| AT-07 | FR-21 | Implemented diagnostic handlers provide useful output |
| AT-08 | FR-22–FR-23 | Build targets and test documentation are usable |
| AT-09 | NFR-01–NFR-10 | Source structure, safety, documentation, and reproducibility are reviewed |

## 4. Requirement Boundaries

- Interrupt-driven keyboard input is not mandatory for the MVP; a carefully bounded polling implementation may be used first.
- CPU exception diagnostics are a limited reliability feature, not a complete debugging framework.
- `meminfo` does not imply a complete memory manager.
- `reboot` and `halt` are platform-dependent low-level operations and must be validated in the chosen emulator.
- Passing a test means the behavior has been observed, not merely that the code compiles.
