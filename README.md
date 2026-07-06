# Mini Linux Shell with Process Scheduler

## Project Overview

A custom Unix/Linux shell implementation in C with integrated process scheduling. This educational project demonstrates core operating system concepts including process creation, management, and CPU scheduling algorithms.

## Directory Structure

```
MiniShell/
├── src/                          # Source files (.c)
│   ├── main.c                   # Main shell loop
│   ├── command_parser.c         # Command parsing logic
│   ├── process_manager.c        # Process management
│   ├── scheduler.c              # Scheduling algorithms
│   ├── execution_engine.c       # Command execution
│   └── background_handler.c     # Background job management
│
├── include/                      # Header files (.h)
│   ├── command_parser.h
│   ├── process_manager.h
│   ├── scheduler.h
│   ├── execution_engine.h
│   └── background_handler.h
│
├── build/                        # Build output directory
│   └── minishell                # Compiled executable
│
├── Makefile                      # Build configuration
└── README.md                     # This file
```

## Features

### Core Shell Features
- ✅ Execute Linux commands (ls, pwd, cd, echo, etc.)
- ✅ Background execution with `&` operator
- ✅ Process monitoring and display
- ✅ Job management
- ✅ Process termination (kill)

### Advanced Features
- ✅ Command parsing with argument handling
- ✅ Process scheduling (FCFS algorithm)
- ✅ Background job tracking
- ✅ Signal handling (CTRL+C graceful handling)
- ⚠️ Pipe support (basic parsing, execution pending)
- ⚠️ Input/Output redirection (basic parsing, execution pending)

## Modules

### 1. **Command Parser** (`command_parser.*`)
Parses user input into a structured Command object
- Extracts command and arguments
- Detects background execution (`&`)
- Identifies pipes (`|`) and redirections (`>`, `<`)
- Trims whitespace and handles special characters

### 2. **Process Manager** (`process_manager.*`)
Maintains a process table and tracks all executed processes
- Stores process metadata (PID, command, status)
- Updates process states
- Displays process information
- Counts running processes

### 3. **Scheduler** (`scheduler.*`)
Implements process scheduling
- First Come First Serve (FCFS) algorithm
- Queue management for processes
- Time tracking per process
- Displays scheduling queue

### 4. **Execution Engine** (`execution_engine.*`)
Handles process creation and execution using system calls
- `fork()`: Create child processes
- `execvp()`: Execute commands
- `waitpid()`: Synchronous wait
- Non-blocking background process checks

### 5. **Background Handler** (`background_handler.*`)
Manages background jobs independently
- Tracks background processes with job IDs
- Updates job status
- Displays background job list
- Handles job termination

## Building the Project

### Prerequisites
- GCC compiler
- Linux/Unix environment (Ubuntu recommended)
- Standard C library (glibc)

### Build Commands

```bash
# Build the project
make

# Build and run immediately
make run

# Clean build artifacts
make clean

# Show available commands
make help
```

## Running the Shell

```bash
# Navigate to project directory
cd MiniShell

# Build the project
make

# Run the shell
./build/minishell
```

## Shell Commands

### System Commands
- `pwd` - Print current working directory
- `cd [path]` - Change directory
- `ls` - List directory contents
- `echo [text]` - Print text

### Shell Built-ins
- `ps` - Display all processes
- `jobs` - Show background jobs
- `kill [pid]` - Terminate a process
- `scheduler` - Display scheduler queue
- `clear` - Clear the screen
- `help` - Show command help
- `exit` - Exit the shell

### Advanced Features
- `command &` - Run command in background
- `command | command2` - Pipe commands (basic)
- `command > file` - Redirect output
- `command < file` - Redirect input

## Usage Examples

```bash
# List files
minishell> ls -la

# Change directory
minishell> cd /home

# Run command in background
minishell> sleep 100 &
[Background] [1234] sleep 100

# Show all processes
minishell> ps

# Show background jobs
minishell> jobs

# Kill a process
minishell> kill 1234

# Display scheduler queue
minishell> scheduler

# Exit shell
minishell> exit
```

## Code Structure & Design

### Command Structure
```c
typedef struct {
    char *command;
    char *args[MAX_ARGS];
    int arg_count;
    int is_background;
    int is_pipe;
    char *pipe_command;
    int is_redirection;
    char *redirect_file;
    int redirect_type;
} Command;
```

### Process Structure
```c
typedef struct {
    pid_t pid;
    char command[256];
    int is_running;
    int is_background;
    int exit_status;
} Process;
```

## Function Flow

```
main()
  ├─ signal_handler() setup
  ├─ initialize modules
  └─ shell_loop()
      ├─ check_background_processes()
      ├─ parse_command()
      ├─ execute_builtin() or
      ├─ execute_background() or
      └─ execute_foreground()
          ├─ fork()
          ├─ execvp()
          └─ waitpid()
```

## Key System Calls Used

| System Call | Purpose |
|-------------|---------|
| `fork()` | Create child processes |
| `execvp()` | Replace process with command |
| `waitpid()` | Wait for child process termination |
| `chdir()` | Change current directory |
| `signal()` | Handle signals (CTRL+C) |
| `kill()` | Send signal to process |

## Error Handling

- Validates process table capacity
- Checks fork() return values
- Handles execvp() failures gracefully
- Manages invalid user input
- Prevents null pointer dereferences

## Limitations & Future Improvements

### Current Limitations
- No pipe execution (parsing only)
- No file redirection execution
- Basic FCFS scheduler only
- No process groups/sessions
- No environment variable handling

### Suggested Improvements
1. Implement full pipe functionality
2. Add file I/O redirection execution
3. Implement Round Robin scheduling
4. Add environment variable support
5. Support for command aliases
6. History of executed commands
7. Tab completion
8. More built-in commands (grep, cat, etc.)
9. Signal forwarding to child processes
10. Job control (fg, bg commands)

## Testing

Test basic functionality:
```bash
# Test 1: Execute simple command
minishell> ls

# Test 2: Background execution
minishell> sleep 30 &
minishell> jobs

# Test 3: Process display
minishell> ps

# Test 4: Kill a process
minishell> kill [pid]
```

## Author Notes

This project implements core OS concepts in an educational context. While simplified compared to real shells (bash, zsh), it demonstrates:
- Process lifecycle management
- Parent-child process relationships
- System call usage
- Signal handling
- Queue management
- Modular code design

## Compilation Notes

The Makefile automatically:
- Creates required directories
- Compiles all source files
- Links object files
- Produces a single executable
- Includes debug symbols (`-g` flag)

## References

- Linux man pages: fork(2), execvp(3), waitpid(2)
- POSIX standards
- Operating Systems concepts textbooks
- CSE 204L course materials

---

**For questions or improvements, refer to the project proposal and course documentation.**
