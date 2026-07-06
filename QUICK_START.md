# QUICK START GUIDE - Mini Linux Shell

## Installation & First Run (60 seconds)

### Prerequisites Check
```bash
# You need: GCC compiler and Linux/Unix environment
gcc --version          # Should show GCC version
uname -a              # Should show Linux
```

### Build the Project
```bash
cd MiniShell
make
```

Expected output:
```
✓ Compiled: src/main.c
✓ Compiled: src/command_parser.c
✓ Compiled: src/process_manager.c
✓ Compiled: src/scheduler.c
✓ Compiled: src/execution_engine.c
✓ Compiled: src/background_handler.c
✓ Build successful: build/minishell
```

### Run the Shell
```bash
./build/minishell
```

You should see:
```
╔══════════════════════════════════════╗
║    Mini Linux Shell with Scheduler   ║
║          CSE 204L - OS Lab           ║
╚══════════════════════════════════════╝

Type 'help' for available commands

minishell>
```

---

## First Commands to Try

### 1. Get Help
```bash
minishell> help
```

### 2. List Files
```bash
minishell> ls
minishell> ls -la
```

### 3. Print Working Directory
```bash
minishell> pwd
```

### 4. Print Text
```bash
minishell> echo "Hello from Mini Shell!"
```

### 5. Run in Background
```bash
minishell> sleep 30 &
```

### 6. See All Processes
```bash
minishell> ps
```

### 7. See Background Jobs
```bash
minishell> jobs
```

### 8. View Scheduler Queue
```bash
minishell> scheduler
```

### 9. Exit the Shell
```bash
minishell> exit
```

---

## Common Tasks

### Task 1: List all files in directory
```bash
minishell> ls -l
```

### Task 2: Change directory
```bash
minishell> cd /home
minishell> pwd
```

### Task 3: Run long command in background
```bash
minishell> find / -name "*.txt" &
minishell> jobs
```

### Task 4: See what processes are running
```bash
minishell> ps
```

### Task 5: Kill a process
```bash
minishell> sleep 100 &
minishell> ps
minishell> kill [PID_FROM_PS]
minishell> ps
```

---

## Understanding the Code

### Option 1: Quick Overview (5 minutes)
```
Read: README.md
```
Contains: Project description, features, commands

### Option 2: Detailed Understanding (30 minutes)
```
Read in order:
1. PROJECT_STRUCTURE.md - See file organization
2. UNDERSTANDING_GUIDE.md - Learn module explanations
3. include/*.h files - See function definitions
4. src/*.c files - See implementations
```

### Option 3: Deep Dive (60+ minutes)
```
Study each module:
1. command_parser.* - How input is parsed
2. execution_engine.* - How commands are executed
3. process_manager.* - How processes are tracked
4. scheduler.* - How processes are queued
5. background_handler.* - How background jobs are managed
6. main.c - How everything ties together
```

---

## Troubleshooting

### Issue: "gcc: command not found"
**Solution**: Install GCC
```bash
# Ubuntu/Debian
sudo apt-get install gcc

# Fedora
sudo dnf install gcc

# macOS
brew install gcc
```

### Issue: "build/obj: No such file or directory"
**Solution**: The Makefile creates this automatically. Try:
```bash
make clean
make
```

### Issue: "command not found: minishell"
**Solution**: Make sure you're in the MiniShell directory
```bash
pwd                  # Check current directory
ls build/minishell   # Should exist
./build/minishell    # Run with ./
```

### Issue: Ctrl+C doesn't work properly
**Solution**: This is normal! Type 'exit' to quit the shell
```bash
minishell> exit
```

### Issue: Background job doesn't show in jobs
**Solution**: Try running 'jobs' again after a moment
```bash
minishell> sleep 10 &
minishell> jobs
minishell> (wait a moment)
minishell> jobs
```

---

## Files You Should Know

| File | Purpose | Where to Start |
|------|---------|----------------|
| README.md | Main documentation | ✓ START HERE |
| PROJECT_STRUCTURE.md | File organization | Then read this |
| UNDERSTANDING_GUIDE.md | Detailed explanations | Then this |
| src/main.c | Main shell loop | For coding |
| include/*.h | Function definitions | Reference |
| src/*.c | Implementations | Deep study |
| Makefile | Build instructions | Auto-used |

---

## Development Workflow

### Every Time You Work on Code

1. **Edit a file**
   ```bash
   # Edit with your editor (VS Code, vim, nano, etc.)
   code src/main.c
   ```

2. **Rebuild**
   ```bash
   make clean
   make
   ```

3. **Test**
   ```bash
   ./build/minishell
   minishell> [test commands]
   minishell> exit
   ```

4. **Repeat**

### Quick Rebuild
```bash
make          # Recompiles only changed files
make run      # Compiles and runs immediately
make clean    # Remove all build files
```

---

## Module Quick Reference

### Command Parser
- **What**: Breaks down user input
- **Example**: "ls -la &" → command="ls", args="-la", background=1
- **Files**: `include/command_parser.h`, `src/command_parser.c`

### Execution Engine
- **What**: Runs commands using fork() and execvp()
- **Example**: Foreground: block until done. Background: return immediately
- **Files**: `include/execution_engine.h`, `src/execution_engine.c`

### Process Manager
- **What**: Tracks all processes created by shell
- **Example**: Stores PID, command, status, type
- **Files**: `include/process_manager.h`, `src/process_manager.c`

### Scheduler
- **What**: Manages process queue
- **Example**: First Come First Serve (FCFS)
- **Files**: `include/scheduler.h`, `src/scheduler.c`

### Background Handler
- **What**: Manages background jobs separately
- **Example**: Job IDs, status tracking
- **Files**: `include/background_handler.h`, `src/background_handler.c`

### Main Shell
- **What**: Ties everything together
- **Example**: Reads input, routes to modules
- **Files**: `src/main.c`

---

## Keyboard Shortcuts

| Key | Action |
|-----|--------|
| Tab | Not implemented (future feature) |
| Ctrl+C | Shows "Use 'exit' command" message |
| Up Arrow | Not implemented (future feature) |
| Enter | Execute command |
| Ctrl+D | Exits shell (EOF) |

---

## Useful Linux Commands to Try

These Linux commands work in the Mini Shell:

```bash
# File operations
minishell> ls                    # List files
minishell> ls -la                # List with details
minishell> pwd                   # Current directory
minishell> cd /tmp               # Change directory
minishell> mkdir testdir         # Create directory
minishell> rm filename           # Remove file
minishell> cp src1 src2          # Copy file

# Text operations
minishell> echo "text"           # Print text
minishell> cat filename          # Show file contents
minishell> grep pattern file     # Find text

# System info
minishell> whoami                # Current user
minishell> date                  # Current date/time
minishell> uname -a              # System info
minishell> df -h                 # Disk usage

# Process operations
minishell> sleep 10              # Sleep for 10 seconds
minishell> sleep 10 &            # Sleep in background
minishell> jobs                  # Show background jobs
minishell> ps                    # Show shell's processes

# Shell operations
minishell> help                  # Show help
minishell> clear                 # Clear screen
minishell> exit                  # Exit shell
```

---

## Tips & Tricks

### Tip 1: Multiple Background Jobs
```bash
minishell> sleep 100 &
[Background] [1234] sleep 100

minishell> sleep 200 &
[Background] [5678] sleep 200

minishell> jobs
# Shows both jobs
```

### Tip 2: Monitor Processes
```bash
minishell> sleep 10 &
minishell> ps
minishell> (wait 10 seconds)
minishell> ps
# Process disappears after it completes
```

### Tip 3: Use Scheduler Queue
```bash
minishell> sleep 5 &
minishell> sleep 10 &
minishell> scheduler
# Shows queue of scheduled processes
```

### Tip 4: View All Features
```bash
minishell> help
# Lists all commands and features
```

---

## Next Steps After Getting Comfortable

1. **Read the code** - Start with src/main.c
2. **Add a feature** - Try adding a new built-in command
3. **Improve scheduler** - Implement Round Robin instead of FCFS
4. **Add pipe support** - Make pipes actually work
5. **Add command history** - Remember previous commands

---

## FAQ

**Q: How do I add a new command?**
A: Edit `src/main.c`, find `execute_builtin()` function, add your command there.

**Q: Can I use pipes and redirection?**
A: Not yet. The parser supports them (you can see them parsed) but execution is not implemented.

**Q: Why does the shell wait for foreground commands?**
A: That's correct behavior! Foreground commands block until done. Use `&` for background.

**Q: How many background jobs can I run?**
A: Up to 50 (defined as MAX_BG_PROCESSES in code).

**Q: What happens if I close the terminal?**
A: All background processes created by the shell will be terminated. Use a proper process manager for persistent jobs.

**Q: Can I modify the scheduler algorithm?**
A: Yes! Edit `src/scheduler.c` to change the scheduling logic.

**Q: How do I debug the shell?**
A: Use `gdb ./build/minishell` for debugging, or add printf() statements to code.

---

## One-Command Quick Start

```bash
cd MiniShell && make run
```

Then type:
```
help
```

Enjoy your Mini Linux Shell! 🐧
