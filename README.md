# 0x41sh - Custom Shell Implementation

A low-level C project implementing a custom shell with a complete libc from scratch. Built without standard libraries using direct system calls for all operations.

## 🚀 Features

- **Custom libc implementation** - 23 functions implemented from scratch
- **Direct system calls** - No standard library dependencies (`-nostdlib -fno-builtin`)
- **Memory allocator** - Complete malloc/free/realloc implementation with free list management
- **Process management** - fork, exec, waitpid, pipes
- **Multiple utilities** - Shell, environment display, process execution, pipe handling

## 🏗️ Architecture

### Core Components
- **crt0.asm** - Custom program entry point (_start)
- **Custom libc** - Complete system call interface
- **Memory management** - Hybrid allocator (64KB static + sbrk fallback)
- **Four executables** - Different system programming demonstrations

### System Calls Used
- Process: `fork` (57), `execve` (59), `waitpid` (61), `exit` (60)
- I/O: `read` (0), `write` (1), `pipe` (22), `dup2` (33), `close` (3)
- Memory: `brk` (12), `sbrk` (12)
- Info: `getpid` (39)

## 📦 Build & Install

```bash
# Build all executables
make

# Build specific targets
make 0x41sh    # Main shell program
make my_env    # Environment display utility
make my_exec   # Process execution utility
make my_pipe   # Pipe implementation

# Clean build files
make clean     # Remove build directory
make fclean    # Remove build + executables
make re        # Full rebuild
```

## 🎯 Usage

### Main Shell (0x41sh)
```bash
# Greet user
./0x41sh --user john
# Output: Hello john

# Test memory allocator
./0x41sh --test
# Output: Memory allocation tests with detailed results

# Show usage
./0x41sh
# Output: Error: missing --user <username> argument
```

### Environment Display (my_env)
```bash
./my_env
# Output: All environment variables (PATH, HOME, etc.)
```

### Process Execution (my_exec)
```bash
# Execute any program with arguments
./my_exec /bin/ls -la /dev
./my_exec /usr/bin/whoami
./my_exec /bin/echo "Hello World"
```

### Pipe Implementation (my_pipe)
```bash
# Pipe command output through another command
./my_pipe /bin/ls -l /dev -- /bin/grep tty
./my_pipe /bin/cat /etc/passwd -- /bin/grep root
./my_pipe /bin/ps aux -- /bin/grep bash
```

## 🧪 Testing

The project includes comprehensive testing:

### Memory Allocator Tests
- Basic allocation/deallocation
- Memory reuse verification
- Realloc with data preservation
- Block coalescing and splitting
- Edge case handling

### System Integration Tests
- Process creation and management
- Inter-process communication via pipes
- Environment variable handling
- File descriptor management

## 🛠️ Technical Details

### Compilation Flags
```
-c -fno-stack-protector -I$(INCLUDE_DIR) -nostdlib -fno-builtin
```

### Linking
```
ld -e _start (custom entry point, no standard startup code)
```

### Memory Layout
- **Static heap**: 64KB pre-allocated
- **Dynamic heap**: sbrk() system call fallback
- **Alignment**: 16-byte aligned allocations
- **Free list**: Linked list with coalescing

## 📁 Project Structure

```
0x41sh/
├── src/
│   ├── main.c              # Main shell program
│   ├── my_env.c           # Environment variables utility
│   ├── my_exec.c          # Process execution utility
│   ├── my_pipe.c          # Pipe implementation
│   └── libc/              # Custom libc (23 functions)
│       ├── brk.c          # Memory system calls
│       ├── close.c        # File operations
│       ├── dup2.c         # File descriptor duplication
│       ├── execve.c       # Program execution
│       ├── exit.c         # Process termination
│       ├── fork.c         # Process creation
│       ├── free.c         # Memory deallocation
│       ├── getline.c      # Line input
│       ├── getpid.c       # Process ID
│       ├── malloc.c       # Memory allocation
│       ├── pipe.c         # Inter-process communication
│       ├── printf.c       # Formatted output
│       ├── putchar.c      # Character output
│       ├── putnbr.c       # Number output
│       ├── puts.c         # String output
│       ├── read.c         # Input operations
│       ├── realloc.c      # Memory reallocation
│       ├── sbrk.c         # Heap management
│       ├── strcmp.c       # String comparison
│       ├── strncmp.c      # String comparison (n chars)
│       ├── waitpid.c      # Process waiting
│       └── write.c        # Output operations
├── include/libc/
│   └── libc.h            # Function declarations
├── build/                # Build artifacts (generated)
├── crt0.asm             # Assembly startup code
├── Makefile             # Build configuration
├── CLAUDE.md            # Development documentation
└── README.md            # This file
```

## 🎓 Educational Purpose

This project demonstrates:
- **Systems programming** - Direct kernel interface
- **Memory management** - Custom allocator implementation
- **Process control** - Unix process model
- **Inter-process communication** - Pipes and file descriptors
- **Assembly integration** - Custom program startup
- **Low-level debugging** - System call tracing with strace

## 📋 Requirements

- Linux x86_64
- gcc compiler
- nasm assembler
- ld linker
- make build system

## 🚨 Important Notes

- **No standard library** - Everything implemented from scratch
- **Direct system calls** - All kernel interaction via inline assembly
- **Educational focus** - Correctness over performance
- **Security considerations** - Minimal error handling for learning purposes

## 🤝 Contributing

This is an educational project. Feel free to:
- Study the implementation
- Test different scenarios
- Report issues or improvements
- Use as reference for systems programming

---

**Built with ❤️ for systems programming education**