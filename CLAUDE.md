# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is **0x41sh**, a low-level C project that implements a custom shell with a minimal libc from scratch, including a complete memory allocator implementation. The project is built without standard libraries (`-nostdlib -fno-builtin`) and uses direct system calls for all operations.

## Build System

The project uses a traditional Makefile build system:

### Core Commands
- `make` or `make all` - Build all executables (0x41sh, my_env, my_exec, my_pipe)
- `make 0x41sh` - Build main executable only
- `make my_env` - Build environment variables display utility
- `make my_exec` - Build process execution utility  
- `make my_pipe` - Build pipe/redirection utility
- `make clean` - Remove build directory
- `make fclean` - Remove build directory and all executables
- `make re` - Full rebuild (fclean + all)

### Build Process
- **C Compiler**: `gcc` with flags: `-c -fno-stack-protector -I$(INCLUDE_DIR) -nostdlib -fno-builtin`
- **Assembler**: `nasm` with `-f elf64`
- **Linker**: `ld` with `-e _start` (custom entry point)
- **Output**: Statically linked ELF 64-bit executable

## Architecture

### Directory Structure
```
├── src/
│   ├── main.c          # Main shell program with user greeting and tests
│   ├── my_env.c        # Environment variables display utility
│   ├── my_exec.c       # Process execution with fork/exec/waitpid
│   ├── my_pipe.c       # Pipe and redirection implementation
│   └── libc/           # Custom libc implementation (23 functions)
├── include/libc/       # Header files for custom libc
├── build/              # Build artifacts (auto-generated)
├── crt0.asm           # Assembly startup code (_start entry point)
├── Makefile           # Build configuration
└── CLAUDE.md          # This documentation file
```

### Core Components

**Startup Process**:
- `crt0.asm` provides the `_start` entry point
- Sets up argc, argv, envp from stack
- Calls main() and handles exit with return value

**Custom libc** (`src/libc/`):
- All functions implemented using direct x86-64 system calls via inline assembly
- No standard library dependencies  
- **I/O functions**: `write()`, `read()`, `putchar()`, `puts()`, `printf()`, `getline()`
- **Memory management**: `malloc()`, `free()`, `realloc()`, `sbrk()`, `brk()`
- **Process control**: `fork()`, `execve()`, `waitpid()`, `exit()`, `getpid()`
- **File operations**: `close()`, `dup2()`, `pipe()`
- **String utilities**: `strcmp()`, `strncmp()`, `putnbr()`

**System Call Interface**:
- Direct system calls via inline assembly (`__asm__ volatile`)
- x86-64 Linux system call convention
- Examples: syscall 1 (write), syscall 60 (exit)

### Key Implementation Details

**printf Implementation**:
- Supports format specifiers: `%s`, `%d`, `%c`, `%%`
- Uses `__builtin_va_list` for variadic arguments
- Error handling with return values

**Memory Management**:
- Custom memory allocator implementation with hybrid approach
- 64KB static heap with fallback to `sbrk()` system call
- Free list management with coalescing and block splitting
- Proper alignment (16-byte aligned on x86_64)
- Full malloc/free/realloc API compatibility

**Low-level Constraints**:
- No standard library includes
- Direct system call interface
- Custom type definitions (`size_t`, `ssize_t`)
- Minimal error handling focused on system call failures

## Testing

The project provides four executables with different functionalities:

### Main Program (0x41sh)
**Command-line Arguments**:
```bash
./0x41sh --user <name>    # Greet user with custom message
./0x41sh --test           # Run memory allocator test suite
./0x41sh                  # Show usage information/error
```

**Memory Allocator Tests** (`--test` flag):
- Basic allocation and deallocation
- Memory reuse and free list management  
- Realloc functionality with data preservation
- Edge cases (malloc(0), free(NULL), etc.)
- Block coalescing and splitting

### Utility Programs
```bash
./my_env                           # Display all environment variables
./my_exec <program> [args...]      # Execute program with fork/exec/waitpid
./my_pipe <cmd1> [args] -- <cmd2> [args]  # Pipe output from cmd1 to cmd2
```

**Examples**:
```bash
./my_exec /bin/ls -la /dev         # Execute ls command
./my_pipe /bin/ls -l /dev -- /bin/grep tty  # List devices and filter for tty
```

## Development Notes

- This is a systems programming project focusing on understanding OS interfaces
- All code must work without standard library support
- System calls are the only interface to the kernel
- Assembly knowledge required for startup code and system call implementation
- Focus on correctness over performance for this educational codebase