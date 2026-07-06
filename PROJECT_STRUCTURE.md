# Mini Shell Project - File Structure & Summary

## Complete Directory Layout

```
d:\Paragroming\Python\chep3\MiniShell\
│
├── README.md                          # Main project documentation
├── UNDERSTANDING_GUIDE.md             # Detailed explanation of all modules
├── Makefile                           # Build configuration
│
├── include/                           # Header files (.h) - Interface definitions
│   ├── command_parser.h              # Command parsing interface
│   ├── process_manager.h             # Process management interface
│   ├── scheduler.h                   # Scheduler interface
│   ├── execution_engine.h            # Execution interface
│   └── background_handler.h          # Background job interface
│
├── src/                               # Source files (.c) - Implementation
│   ├── main.c                        # Main shell loop (500+ lines)
│   ├── command_parser.c              # Parser implementation (170+ lines)
│   ├── process_manager.c             # Process tracking (100+ lines)
│   ├── scheduler.c                   # Scheduling logic (120+ lines)
│   ├── execution_engine.c            # Execution logic (100+ lines)
│   └── background_handler.c          # Background job tracking (130+ lines)
│
└── build/                             # Build output directory
    ├── minishell                     # Compiled executable (created after make)
    └── obj/                          # Object files (created after make)
        ├── main.o
        ├── command_parser.o
        ├── process_manager.o
        ├── scheduler.o
        ├── execution_engine.o
        └── background_handler.o
```

---

## File Descriptions

### Documentation Files

#### README.md (Main Documentation)
- Project overview
- Features list
- Building instructions
- Command reference
- Usage examples
- Architecture overview
- System calls reference

#### UNDERSTANDING_GUIDE.md (Learning Guide)
- Module-by-module explanation
- Step-by-step command execution flow
- Code flow diagrams
- Data structure explanations
- System call explanations
- Memory management details
- Common questions & answers

---

### Build Configuration

#### Makefile
```makefile
all:        # Build the project
run:        # Build and run
clean:      # Remove build files
help:       # Show this help
```

Commands:
```bash
make          # Compile everything
make run      # Compile and execute
make clean    # Remove build artifacts
```

---

### Header Files (include/)

Each `.h` file defines the interface for a module:

#### command_parser.h (185 lines)
```c
// Data structure for parsed command
typedef struct Command { ... }

// Functions
parse_command()       // Parse user input
display_command()     // Debug output
free_command()        // Memory cleanup
```

#### process_manager.h (100 lines)
```c
// Data structure for process info
typedef struct Process { ... }

// Functions
init_process_manager()
add_process()
update_process_status()
display_all_processes()
get_running_process_count()
kill_process()
```

#### scheduler.h (95 lines)
```c
// Data structure for scheduled process
typedef struct ScheduledProcess { ... }

// Functions
init_scheduler()
schedule_process()
get_next_process()
display_queue()
update_process_time()
remove_from_queue()
```

#### execution_engine.h (85 lines)
```c
// Functions
execute_command()        // Basic fork/exec
execute_foreground()     // Fork + wait
execute_background()     // Fork only
check_background_processes()
wait_for_process()
build_command_string()
```

#### background_handler.h (100 lines)
```c
// Data structure for background job
typedef struct BackgroundProcess { ... }

// Functions
init_background_handler()
add_background_process()
display_background_processes()
update_background_status()
remove_background_process()
get_background_process()
get_bg_process_count()
```

---

### Source Files (src/)

Each `.c` file implements the interface from its corresponding `.h` file:

#### main.c (~550 lines) - The Heart of the Shell
```c
// Global variables
shell_running           // Control shell loop

// Functions
signal_handler()        // CTRL+C handling
display_welcome()       // Show startup message
display_help()          // Show command help
execute_builtin()       // Handle built-in commands
shell_loop()            // Main shell loop
main()                  // Entry point
```

**Key Features**:
- Reads user input
- Routes to appropriate handler
- Manages shell lifecycle
- Handles signals (CTRL+C)
- Displays prompts and messages

**Built-in Commands Implemented**:
- help, exit, clear
- ps (process list)
- jobs (background jobs)
- scheduler (view queue)
- kill (terminate process)
- cd (change directory)

#### command_parser.c (~170 lines)
```c
// Helper functions
trim_string()           // Remove whitespace

// Public functions
parse_command()         // Parse input string
display_command()       // Debug display
free_command()          // Memory cleanup
```

**What It Does**:
- Identifies background jobs (&)
- Detects pipes (|)
- Finds redirections (>, <)
- Splits command and arguments
- Allocates memory for strings

#### process_manager.c (~105 lines)
```c
// Global data
process_table[]         // Array of Process structures
process_count          // Number of tracked processes

// Public functions
init_process_manager()
add_process()
update_process_status()
get_process()
display_all_processes()
get_running_process_count()
kill_process()
```

**Responsibilities**:
- Maintain process table
- Track all executed processes
- Update process states
- Display process information

#### scheduler.c (~125 lines)
```c
// Global data
queue[]                // Process queue
queue_size            // Current queue size
current_algorithm     // FCFS or RR

// Public functions
init_scheduler()
schedule_process()
get_next_process()
display_queue()
get_scheduler_name()
update_process_time()
remove_from_queue()
```

**Scheduling Logic**:
- FCFS (First Come First Serve)
- Queue-based management
- Process ordering
- Time tracking

#### execution_engine.c (~110 lines)
```c
// Public functions
execute_command()           // Basic execution
execute_foreground()        // Block until done
execute_background()        // Non-blocking
check_background_processes()  // Check completion
wait_for_process()          // Wait for specific PID
build_command_string()      // Format command
```

**System Calls Used**:
- `fork()` - Create process
- `execvp()` - Execute command
- `waitpid()` - Wait for child

#### background_handler.c (~135 lines)
```c
// Global data
bg_processes[]          // Background job list
bg_count               // Number of jobs
next_job_id            // Job numbering

// Public functions
init_background_handler()
add_background_process()
display_background_processes()
update_background_status()
remove_background_process()
get_background_process()
get_bg_process_count()
```

**Job Management**:
- Track background processes
- Assign job IDs
- Monitor job status
- Clean up completed jobs

---

## Lines of Code Summary

```
Header Files:        ~565 lines (interfaces & documentation)
Implementation:      ~1,095 lines (actual code)
Documentation:       ~1,200 lines (README + guides)
────────────────────────────
Total:             ~2,860 lines
```

Breakdown by module:
- Command Parser:    ~355 lines (.h + .c)
- Process Manager:   ~205 lines (.h + .c)
- Scheduler:         ~220 lines (.h + .c)
- Execution Engine:  ~195 lines (.h + .c)
- Background Handler: ~235 lines (.h + .c)
- Main Shell:        ~650 lines (main + docs)

---

## Building Process

### Step 1: Create Object Files
```
gcc -Wall -Wextra -std=c99 -Iinclude -c src/main.c -o build/obj/main.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/command_parser.c -o build/obj/command_parser.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/process_manager.c -o build/obj/process_manager.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/scheduler.c -o build/obj/scheduler.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/execution_engine.c -o build/obj/execution_engine.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/background_handler.c -o build/obj/background_handler.o
```

### Step 2: Link Object Files
```
gcc -Wall -Wextra -std=c99 -o build/minishell \
    build/obj/main.o \
    build/obj/command_parser.o \
    build/obj/process_manager.o \
    build/obj/scheduler.o \
    build/obj/execution_engine.o \
    build/obj/background_handler.o -lm
```

Result: `build/minishell` (executable binary)

---

## Compilation Flags Explained

| Flag | Purpose |
|------|---------|
| `-Wall` | Show all warnings |
| `-Wextra` | Show extra warnings |
| `-std=c99` | Use C99 standard |
| `-g` | Include debug symbols |
| `-I include` | Header search path |
| `-o filename` | Output filename |
| `-lm` | Link math library |

---

## Code Organization Principles

### 1. Modularity
- Each module has one responsibility
- Clear interface (.h files)
- Minimal dependencies

### 2. Separation of Concerns
```
Parsing     → command_parser
Execution   → execution_engine
Tracking    → process_manager
Scheduling  → scheduler
Job Control → background_handler
```

### 3. Data Encapsulation
- Global data in each .c file (static)
- Access through public functions
- No direct struct manipulation

### 4. Memory Management
- Allocate in parse
- Use in main
- Deallocate after use
- No memory leaks

### 5. Clear Naming
- Functions: verb_noun pattern
  - `parse_command()`
  - `add_process()`
  - `execute_background()`
- Variables: noun pattern
  - `process_table`
  - `command_parser`
  - `shell_running`

---

## Integration Points

How modules connect:

```
Input
  ↓
main.c reads input
  ↓
command_parser.c parses
  ↓
Check if built-in
  ├─ YES: execute_builtin()
  │        └─ Direct action
  │
  └─ NO: execution_engine.c
          ├─ fork()
          ├─ execvp()
          └─ Return PID
               ↓
          process_manager.c
          ├─ add_process()
          └─ update_status()
               ↓
          scheduler.c
          ├─ schedule_process()
          └─ manage queue
               ↓
          background_handler.c (if &)
          ├─ add_background_process()
          └─ track job
               ↓
          Display prompt
```

---

## Quick Reference

### To Build
```bash
cd MiniShell
make
```

### To Run
```bash
./build/minishell
```

### To Clean
```bash
make clean
```

### To Understand Code
1. Read: UNDERSTANDING_GUIDE.md (learn concepts)
2. Read: README.md (project overview)
3. Read: include/*.h (interface definitions)
4. Read: src/*.c (implementation details)

### Key Files to Start With
1. `main.c` - Understand shell loop first
2. `command_parser.c` - See how input is parsed
3. `execution_engine.c` - How commands are executed
4. Other modules - Study as needed

---

## Development Notes

### Code Style
- K&R style bracing
- 4-space indentation
- Functions documented with comments
- Clear variable names

### Testing
```bash
# Test 1: Build without errors
make clean && make

# Test 2: Run the shell
make run

# Test 3: Try commands
minishell> ls
minishell> pwd
minishell> sleep 10 &
minishell> jobs
minishell> help
minishell> exit
```

### Debugging
```bash
# Compile with debug symbols (included)
# Use gdb
gdb ./build/minishell
(gdb) run
(gdb) break main
(gdb) continue
```

---

## Summary

This Mini Shell project demonstrates:
✓ Modular C programming
✓ Process management (fork, exec, wait)
✓ Data structure design
✓ System call usage
✓ Memory management
✓ Signal handling
✓ Queue-based scheduling
✓ Interactive UI

**Total Lines**: ~2,860
**Modules**: 6
**Files**: 12 (6 headers + 6 sources + documentation)
**Supported Commands**: 20+
**Compilation**: Single command (make)
**Documentation**: Comprehensive

Ready to compile and run!
