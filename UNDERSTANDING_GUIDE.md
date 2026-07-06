# Mini Shell - Complete Code Understanding Guide

This guide explains how each module works and how they interact with each other.

## Quick Start

```bash
cd MiniShell
make
./build/minishell
```

Type `help` inside the shell to see available commands.

---

## 1. Module Overview & Dependencies

```
┌─────────────────────────────────────────────────────────┐
│                      main.c (Shell Loop)               │
│  - Displays prompt                                      │
│  - Reads user input                                     │
│  - Routes commands to modules                           │
└──────────┬─────────────────────────────────────────────┘
           │
    ┌──────┴──────┬─────────────┬──────────────┬──────────────┐
    │             │             │              │              │
    ▼             ▼             ▼              ▼              ▼
┌────────┐  ┌──────────┐  ┌──────────┐  ┌────────────┐  ┌──────────────┐
│Command │  │Execution │  │Process   │  │Scheduler   │  │Background    │
│Parser  │  │Engine    │  │Manager   │  │            │  │Handler       │
└────────┘  └──────────┘  └──────────┘  └────────────┘  └──────────────┘
  Parse        Execute      Track          Queue           Job
  Input        Commands     Processes      Processes       Management
```

---

## 2. Detailed Module Explanations

### A. COMMAND PARSER (command_parser.*)

**Purpose**: Break down user input into usable parts

**Key Data Structure**:
```c
Command {
    command         // What to run (e.g., "ls")
    args[]          // Arguments (e.g., "-la", "/home")
    arg_count       // How many args
    is_background   // Does it end with "&"?
    is_pipe         // Does it have "|"?
    is_redirection  // Does it have ">" or "<"?
}
```

**Step-by-Step Parsing Process**:
1. Check if last character is `&` → background job
2. Search for `|` → pipe command
3. Search for `>` or `<` → redirection
4. Split remaining string by spaces → command and arguments
5. Store everything in Command structure

**Example - Input: "ls -la > output.txt"**
```
Input: "ls -la > output.txt"
        ↓
1. Not ending with & → is_background = 0
2. No | found → is_pipe = 0
3. Has > found → is_redirection = 1, redirect_file = "output.txt"
4. Command left: "ls -la"
5. Result:
   - command = "ls"
   - args = ["ls", "-la", NULL]
   - is_redirection = 1
   - redirect_file = "output.txt"
```

**Functions**:
- `parse_command()` - Main parsing function
- `display_command()` - Debug output
- `free_command()` - Memory cleanup

---

### B. EXECUTION ENGINE (execution_engine.*)

**Purpose**: Actually run the commands using system calls

**How It Works**:

```c
execute_command(Command cmd)
    │
    ├─ fork()           // Create child process
    │  ├─ Child (pid=0)
    │  │   └─ execvp()  // Replace with new program
    │  │       └─ Program runs or error
    │  │
    │  └─ Parent (pid>0)
    │      └─ Returns PID
    │
    └─ Returns PID of created process
```

**Two Execution Modes**:

1. **Foreground**: Command blocks until complete
   ```
   User types: "ls"
   ├─ Fork created
   ├─ Child executes "ls"
   ├─ Parent WAITS with waitpid()
   └─ Prompt returns after "ls" finishes
   ```

2. **Background**: Command runs while shell continues
   ```
   User types: "sleep 100 &"
   ├─ Fork created
   ├─ Child executes "sleep"
   ├─ Parent DOESN'T WAIT
   └─ Prompt returns immediately
   ```

**Key Functions**:
- `execute_command()` - Basic fork/exec
- `execute_foreground()` - Fork + wait
- `execute_background()` - Fork only, no wait
- `check_background_processes()` - Non-blocking check for completed jobs

---

### C. PROCESS MANAGER (process_manager.*)

**Purpose**: Keep track of ALL processes the shell created

**Process Table** (Global Array):
```c
Process process_table[MAX_PROCESSES] = {
    {pid: 1234, command: "ls -la", is_running: 1, is_background: 0},
    {pid: 5678, command: "sleep 100", is_running: 1, is_background: 1},
    {pid: 9012, command: "echo hello", is_running: 0, is_background: 0}
}
```

**What It Tracks**:
- Process ID (PID)
- Command executed
- Whether it's still running
- Whether it's background or foreground
- Exit status

**Typical Flow**:
```
execute_background("sleep 100")
    ├─ Creates PID 1234
    └─ Returns 1234
         ↓
    add_process(1234, "sleep 100", 1)
         ├─ Finds empty slot in table
         ├─ Records: pid, command, running=1, background=1
         └─ Increments process_count

Later: ps command
    └─ display_all_processes()
        └─ Prints all entries from table
```

**Functions**:
- `add_process()` - Add to table
- `update_process_status()` - Mark as terminated
- `display_all_processes()` - Print the table
- `get_running_process_count()` - Count active processes

---

### D. SCHEDULER (scheduler.*)

**Purpose**: Manage process execution order (educational feature)

**Simple FCFS (First Come First Serve)**:
```
Queue:
1. sleep 100  (added first)
2. ls -la     (added second)
3. echo hi    (added third)

Execution Order:
├─ Process sleep 100 (First In)
├─ Process ls -la
└─ Process echo hi (Last In)
```

**Queue Structure**:
```c
Queue {
    pid: 1234, command: "sleep 100", position: 0
    pid: 5678, command: "ls -la", position: 1
    pid: 9012, command: "echo hi", position: 2
}
```

**Functions**:
- `schedule_process()` - Add to queue
- `get_next_process()` - Get from front
- `display_queue()` - Show queue
- `remove_from_queue()` - Remove when done

---

### E. BACKGROUND HANDLER (background_handler.*)

**Purpose**: Keep tabs on background jobs separately for easier management

**Job Management**:
```c
Job ID: 1  PID: 1234  Command: "sleep 100"    Status: Running
Job ID: 2  PID: 5678  Command: "find /"        Status: Running
Job ID: 3  PID: 9012  Command: "sort data"     Status: Terminated
```

**Why Separate from Process Manager?**
- Process Manager: All processes
- Background Handler: Background jobs only (easier "jobs" command)
- Job IDs: Human-friendly numbering (1, 2, 3...)

**Functions**:
- `add_background_process()` - Track background job
- `update_background_status()` - Check if finished
- `display_background_processes()` - Show "jobs" list
- `remove_background_process()` - Clean up done jobs

---

## 3. Complete Command Execution Flow

Let's trace: `ls -la > output.txt`

```
Step 1: User Input
├─ User types: "ls -la > output.txt"
└─ Shell reads into input buffer

Step 2: Parsing
├─ parse_command("ls -la > output.txt")
├─ Not background (no &) → is_background = 0
├─ Has redirection (>) → is_redirection = 1
├─ redirect_file = "output.txt"
├─ Command remaining: "ls -la"
└─ Result:
   {command: "ls", args: ["ls", "-la"], is_redirection: 1, 
    redirect_file: "output.txt"}

Step 3: Execution Decision
├─ Is it built-in? (cd, ps, jobs, etc.) → NO
├─ Is is_background = 1? → NO
├─ Execute as FOREGROUND command
└─ Call: execute_foreground(cmd)

Step 4: Execute (Foreground)
├─ fork() → child_pid = 1234
├─ In child process:
│  ├─ [Redirection would happen here]
│  ├─ execvp("ls", ["ls", "-la"])
│  └─ "ls" program takes over, prints to stdout
│
└─ In parent process:
   ├─ waitpid(1234, &status, 0) ← BLOCKS HERE
   ├─ Waits for child to finish
   ├─ Child terminates
   ├─ waitpid returns
   └─ Continue

Step 5: Record & Display
├─ add_process(1234, "ls -la", 0)
│  └─ Stored in process_table
├─ schedule_process(1234, "ls -la")
│  └─ Added to scheduler queue
├─ update_process_status(1234, 0)
│  └─ Mark as terminated
└─ Show next prompt
```

---

## 4. Example: Background Job

Command: `sleep 100 &`

```
Step 1: Parse
├─ Input: "sleep 100 &"
├─ is_background = 1 (found &)
└─ Command: "sleep 100"

Step 2: Check if Built-in
├─ "sleep" is not built-in
└─ Execute as BACKGROUND

Step 3: Execute (Background)
├─ fork() → child_pid = 5678
├─ Child:
│  └─ execvp("sleep", ["sleep", "100"])
│      └─ Sleeps for 100 seconds
├─ Parent:
│  ├─ Does NOT wait
│  ├─ Returns immediately with PID 5678
│  └─ Prompt returns immediately
└─ Both continue simultaneously

Step 4: Tracking
├─ add_process(5678, "sleep 100", 1)
│  └─ Mark as background
├─ add_background_process(5678, "sleep 100")
│  └─ Assign Job ID: 1
├─ schedule_process(5678, "sleep 100")
│  └─ Add to scheduler queue
└─ Print: "[Background] [5678] sleep 100\n[Job 1]"

Step 5: User Continues
├─ Shell waits for next command
├─ Meanwhile, "sleep 100" runs in background
└─ User can type more commands

Step 6: Job Completion (After 100 seconds)
├─ check_background_processes()
│  └─ Calls waitpid(-1, &status, WNOHANG)
│      └─ Checks for ANY completed child
├─ Child finished
├─ Parent prints: "[Job 1] Process 5678 terminated"
└─ User sees notification during next command
```

---

## 5. Code Flow Diagram - Main Shell Loop

```
while (shell_running) {
    
    1. CHECK BACKGROUND JOBS
    ├─ check_background_processes()
    │  └─ waitpid with WNOHANG (non-blocking)
    │      └─ Catch any completed child processes
    │
    └─ update_background_status()
       └─ Update job statuses

    2. DISPLAY PROMPT
    ├─ Print "minishell> "
    └─ Flush output buffer

    3. READ INPUT
    ├─ fgets(input, 256, stdin)
    ├─ Remove newline: input[strcspn(...)] = 0
    └─ Skip empty lines

    4. PARSE COMMAND
    ├─ cmd = parse_command(input)
    │  ├─ Check for &, |, >, <
    │  ├─ Split by spaces
    │  └─ Return Command struct
    └─ Skip if command is NULL

    5. ROUTE COMMAND
    ├─ IF built-in (help, exit, ps, jobs, etc.)
    │  └─ execute_builtin(cmd)
    │     └─ Perform special action
    │        └─ FREE & CONTINUE
    │
    └─ ELSE external command
       ├─ IF is_background?
       │  │
       │  └─ execute_background(cmd)
       │     ├─ fork()
       │     ├─ Child: execvp()
       │     └─ Parent: RETURN immediately
       │         ├─ add_process()
       │         ├─ schedule_process()
       │         ├─ add_background_process()
       │         └─ Print job info
       │
       └─ ELSE (foreground)
          └─ execute_command(cmd)
             ├─ fork()
             ├─ Child: execvp()
             └─ Parent: waitpid() ← BLOCKS
                 ├─ Wait for child
                 ├─ Child finishes
                 ├─ add_process()
                 ├─ schedule_process()
                 ├─ update_process_status()
                 └─ Return to prompt

    6. CLEANUP
    └─ free_command(cmd)
       └─ Free allocated memory

    7. LOOP BACK TO STEP 1
}
```

---

## 6. Building & Compilation

**The Makefile handles**:
```
Source files (.c)    ──gcc─→   Object files (.o)   ──gcc─→   Executable
command_parser.c              command_parser.o
process_manager.c             process_manager.o
scheduler.c        ──────→    scheduler.o        ──────→    minishell
execution_engine.c            execution_engine.o
background_handler.c          background_handler.o
main.c                         main.o
```

**Compilation flags**:
- `-Wall -Wextra` - Show all warnings
- `-std=c99` - Use C99 standard
- `-g` - Include debug symbols (for gdb)
- `-I include` - Look for headers in include folder

---

## 7. Key Concepts Explained

### fork() - Create New Process
```c
pid_t pid = fork();

if (pid == -1) {
    // ERROR: couldn't create process
    perror("fork failed");
}
else if (pid == 0) {
    // CHILD PROCESS (new)
    // I'm the new process
    // Same code, separate memory
}
else {
    // PARENT PROCESS (original)
    // pid = ID of child I just created
    // I know about my child
}
```

**Memory**: Child gets copy of parent's memory at fork time. Changes don't affect parent.

### execvp() - Replace Program
```c
execvp("ls", ["ls", "-la"]);
// ├─ Searches PATH for "ls" program
// ├─ Loads "ls" into memory
// ├─ Replaces current process image
// └─ NEVER RETURNS (unless error)

// If error:
if (execvp(...) == -1) {
    perror("execvp failed");
    exit(1);
}
```

### waitpid() - Parent Waits for Child
```c
int status;
waitpid(child_pid, &status, 0);
// ├─ Suspends parent
// ├─ Waits for child to finish
// ├─ Gets child's exit status
// └─ Parent continues

// Check if exited normally:
if (WIFEXITED(status)) {
    int exit_code = WEXITSTATUS(status);
}

// Non-blocking version:
pid_t result = waitpid(-1, &status, WNOHANG);
// └─ Returns immediately
//    └─ 0 if no child finished
//    └─ PID if child finished
//    └─ -1 if error
```

---

## 8. Memory Management

**Static (No cleanup needed)**:
- Global process_table[] - Fixed size
- Global scheduler queue[] - Fixed size
- Global bg_processes[] - Fixed size

**Dynamic (Manual cleanup)**:
- cmd.command - malloced, freed in free_command()
- cmd.args[] - malloced, freed in free_command()
- cmd.pipe_command - malloced, freed in free_command()
- cmd.redirect_file - malloced, freed in free_command()

**Pattern**:
```c
// Allocate
char *ptr = malloc(size);
strcpy(ptr, data);

// Use
// ...

// Free
if (ptr) {
    free(ptr);
    ptr = NULL;  // Good practice
}
```

---

## 9. Testing Your Understanding

### Test 1: Simple Command
```bash
minishell> echo "Hello World"
```
Expected: Prints "Hello World"
Flow: Parse → Execute → Display → Prompt

### Test 2: Background Job
```bash
minishell> sleep 30 &
minishell> jobs
```
Expected: Sleep runs, appears in jobs list

### Test 3: Process List
```bash
minishell> ls &
minishell> sleep 10 &
minishell> ps
```
Expected: See both processes in table

### Test 4: Scheduler
```bash
minishell> sleep 5 &
minishell> sleep 10 &
minishell> scheduler
```
Expected: See queue with both processes

---

## 10. Common Questions

**Q: Why fork before execvp?**
A: execvp replaces the process. Without fork, the shell would be replaced and can't continue. Fork creates a child to be replaced while parent continues.

**Q: What's WNOHANG?**
A: Non-blocking wait. Check if child finished without pausing parent. Used to detect background job completion while accepting new input.

**Q: How are background jobs tracked?**
A: Both process_manager and background_handler track them. Process manager: all processes. Background handler: background jobs only (easier for "jobs" command).

**Q: Why is memory freed after each command?**
A: Command structure is temporary - used once then discarded. Must free to prevent memory leaks.

**Q: How does pipe redirection work (theoretically)?**
A: Creating two processes, connecting stdout of first to stdin of second using pipe(). Currently parsed but not executed.

---

## 11. Next Steps to Learn

1. **Add pipe execution**: Implement pipe() and dup2()
2. **Add file redirection**: Implement open(), close(), dup2()
3. **Add Round Robin**: Implement time-based scheduling
4. **Add job control**: Implement fg/bg commands with SIGSTOP/SIGCONT
5. **Add history**: Store and retrieve previous commands
6. **Add aliases**: Create command shortcuts

---

## Summary

- **Command Parser**: Breaks down user input ✓
- **Execution Engine**: Creates processes and runs commands ✓
- **Process Manager**: Tracks all processes ✓
- **Scheduler**: Manages process queue ✓
- **Background Handler**: Manages background jobs ✓
- **Main Loop**: Ties everything together ✓

All modules work together to create a functional Linux shell!
