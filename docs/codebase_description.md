# xv6-ARM Operating System

## Overview
This is an ARM port of the MIT xv6 teaching operating system, designed to run on ARM architecture processors including the Raspberry Pi. xv6 is a re-implementation of Dennis Ritchie's and Ken Thompson's Unix Version 6 (v6), providing a minimal but complete Unix-like operating system that serves as an excellent educational platform for understanding operating system concepts.

This implementation includes a complete kernel with process management, virtual memory, file system, device drivers, and a collection of user-space utilities, all adapted for the ARM architecture.

## Features
- **Complete Unix-like Kernel**: Process scheduling, virtual memory management, system calls
- **ARM Architecture Support**: Fully adapted for ARM processors with proper MMU and interrupt handling
- **File System**: Simple but functional file system with support for directories, files, and basic operations
- **Shell and Utilities**: Interactive shell with common Unix utilities (ls, cat, echo, grep, etc.)
- **Device Drivers**: UART console, timer, and interrupt controller drivers
- **Educational Focus**: Clean, readable code designed for learning operating system concepts

## Architecture Overview

### Kernel Subsystems
| Component | Files | Description |
|-----------|-------|-------------|
| **Process Management** | `proc.c`, `proc.h` | Process creation, scheduling, context switching |
| **Memory Management** | `vm.c`, `kalloc.c`, `buddy.c` | Virtual memory, page allocation, buddy allocator |
| **File System** | `fs.c`, `fs.h`, `file.c`, `file.h` | Inode-based file system with directories |
| **System Calls** | `syscall.c`, `sysfile.c`, `sysproc.c` | System call interface and implementations |
| **Device Drivers** | `console.c`, `device/` | UART, timer, interrupt controller drivers |
| **Synchronization** | `spinlock.c`, `spinlock.h` | Spinlocks for kernel synchronization |
| **ARM Support** | `arm.c`, `arm.h`, `mmu.h` | ARM-specific CPU and MMU management |

### Assembly Components
| File | Purpose |
|------|---------|
| `entry.S` | Kernel entry point and early boot code |
| `asm.S` | Low-level ARM assembly routines |
| `swtch.S` | Context switching between processes |
| `trap_asm.S` | Trap and interrupt entry points |
| `initcode.S` | First user process initialization |

### User Programs
| Program | Description |
|---------|-------------|
| `sh` | Interactive shell with command parsing and execution |
| `ls` | List directory contents |
| `cat` | Display file contents |
| `echo` | Display text |
| `grep` | Text pattern searching |
| `mkdir` | Create directories |
| `rm` | Remove files |
| `wc` | Word count utility |
| `usertests` | Comprehensive system test suite |

## System Architecture

### Boot Sequence
1. **Hardware Reset**: ARM processor starts execution at the reset vector
2. **Entry Point** (`entry.S`): Sets up initial stack and jumps to kernel
3. **Kernel Main** (`main.c`): Initializes all kernel subsystems:
   - UART for console output
   - Memory management (VMM, page tables, buddy allocator)
   - Trap handling and interrupt controller
   - Process management
   - File system and buffer cache
   - Timer for process scheduling
4. **First Process**: Creates initial user process (`init`)
5. **Scheduler**: Starts the process scheduler loop

### Memory Layout
- **Kernel Space**: Lower memory region with kernel code and data
- **User Space**: Higher memory region for user processes
- **Page Tables**: ARM MMU manages virtual-to-physical address translation
- **Stack Management**: Separate stacks for different ARM processor modes

### System Call Interface
The kernel provides a comprehensive system call interface including:
- **File Operations**: `open`, `read`, `write`, `close`, `unlink`
- **Process Management**: `fork`, `exec`, `wait`, `exit`, `getpid`
- **Memory Management**: `sbrk` for heap allocation
- **I/O Operations**: Console and file I/O
- **Directory Operations**: `mkdir`, `chdir`

## Getting Started

### Prerequisites
- **ARM Cross-Compiler**: `arm-none-eabi-gcc` toolchain
- **QEMU**: ARM system emulator for testing
- **Make**: Standard build system
- **Linux/Unix Environment**: For development and building

### Building the System
```bash
# Clone or extract the source code
cd /path/to/xv6-arm

# Build the kernel and user programs
make clean
make

# This will generate:
# - kernel.elf: The kernel binary
# - fs.img: File system image with user programs
# - Various .o object files in build/
```

### Running in QEMU
```bash
# Start the system in QEMU
 make qemu

# You should see boot messages followed by:
init: starting sh
$ 
```

### Available Commands
Once the shell starts, you can use these commands:
```bash
$ ls                    # List files
$ cat filename          # Display file contents
$ echo "hello world"    # Print text
$ mkdir dirname         # Create directory
$ rm filename          # Remove file
$ usertests            # Run system tests
$ grep pattern file    # Search for patterns
$ wc filename          # Count words/lines
```

## Development and Debugging

### File Structure
```
/
├── Kernel Source Files
│   ├── main.c, start.c      # Kernel initialization
│   ├── proc.c, proc.h       # Process management
│   ├── vm.c, kalloc.c       # Memory management
│   ├── fs.c, file.c         # File system
│   ├── syscall.c            # System call handling
│   └── device/              # Hardware drivers
├── Assembly Files
│   ├── entry.S              # Boot and entry
│   ├── swtch.S              # Context switching
│   └── trap_asm.S           # Interrupt handling
├── User Programs
│   └── usr/                 # Shell and utilities
└── Build System
    ├── Makefile             # Main build configuration
    └── tools/               # Build utilities
```

### Key System Components

#### Process Scheduler
- Round-robin scheduling with time slicing
- Process states: UNUSED, EMBRYO, SLEEPING, RUNNABLE, RUNNING, ZOMBIE
- Context switching implemented in assembly (`swtch.S`)

#### Virtual Memory
- ARM MMU with page tables
- Separate address spaces for kernel and user processes
- Copy-on-write fork implementation
- Demand paging for efficient memory usage

#### File System
- Simple inode-based file system
- Directory structure with parent/child relationships
- Block allocation and free space management
- Buffer cache for disk I/O optimization

#### Device Drivers
- **UART Driver**: Serial console for input/output
- **Timer Driver**: System tick for process scheduling
- **Interrupt Controller**: Manages hardware interrupts

### Debugging
- Use GDB with QEMU for kernel debugging
- Add debug prints with `cprintf()` function
- Monitor system calls and process states
- Use the `usertests` program to verify system functionality

## Technical Notes

### ARM-Specific Adaptations
- **MMU Configuration**: ARM page tables and memory mapping
- **Interrupt Handling**: ARM interrupt vectors and processor modes
- **Context Switching**: ARM register saving/restoring
- **System Calls**: ARM software interrupt (SWI) mechanism

### Build System
The Makefile is configured for ARM cross-compilation and includes:
- Proper compiler flags for ARM target
- Linker script for ARM memory layout
- File system image creation
- QEMU integration for testing

### Testing
Run the comprehensive test suite:
```bash
$ usertests
# This will test various system components including:
# - Process creation and management
# - File system operations
# - Memory management
# - System call interface
```

## Features
- **Minimal Unix-like Kernel**: Process management, virtual memory, system calls.
- **ARM Support**: All low-level CPU, trap, and MMU code adapted for ARM.
- **Shell and Userland**: Simple shell and standard Unix utilities (ls, cat, echo, etc.).
- **File System**: xv6-style file system with support for basic file operations.
- **UART Console**: Serial console for kernel and shell I/O.
- **QEMU Compatibility**: Easily testable in QEMU before deploying to hardware.

## Key ARM-Specific Components
- **CPU and MMU Initialization**: Implemented in `arm.c`, `arm.h`, `mmu.h`, and associated assembly files. Handles setting up the ARM page tables, enabling the MMU, and configuring CPU modes.
- **Trap and Interrupt Handling**: Assembly files (`asm.S`, `trap_asm.S`, `entry.S`) provide the trap vector and interrupt entry points. Kernel C code handles dispatch and processing.
- **UART/Console**: `console.c` and device drivers in `device/` configure and use the Raspberry Pi’s UART for boot and shell interaction.
- **Linker Script**: `kernel.ld` ensures the kernel is loaded at the correct physical address for ARM.

## Porting Notes
- **Architecture-Specific Files**: All files related to CPU initialization, assembly, MMU, and device drivers are ARM-specific and differ from the x86/RISC-V versions of xv6.
- **Build System**: The `Makefile` and build scripts are set up for ARM toolchains. Adjust toolchain paths if necessary for your environment.
- **Testing**: QEMU is used for initial bring-up. For real Raspberry Pi 5 hardware, further adaptation (especially for new peripherals) may be required.

## Usage Example
```bash
$ ls
.              1 1 512
..             1 1 512
cat            2 2 8620
echo           2 3 8340
grep           2 4 9528
init           2 5 8560
kill           2 6 8332
ln             2 7 8364
ls             2 8 9332
mkdir          2 9 8412
rm             2 10 8404
sh             2 11 13532
stressfs       2 12 8616
usertests      2 13 32956
wc             2 14 8904
zombie         2 15 8184
UNIX           2 16 7828
console        3 17 0
$
```
This demonstrates a successful boot, shell launch, and file system access.
