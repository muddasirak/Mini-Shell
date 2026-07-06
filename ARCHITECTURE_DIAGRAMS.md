# Mini Shell - Visual Architecture & Flow Diagrams

## 1. Project Architecture Diagram

```
┌─────────────────────────────────────────────────────────────────┐
│                      MINI LINUX SHELL                          │
│                      (main.c - main loop)                      │
└──────────────────────────┬──────────────────────────────────────┘
                           │
         ┌─────────────────┼──────────────────┐
         │                 │                  │
         ▼                 ▼                  ▼
    ┌─────────┐      ┌──────────┐      ┌─────────────┐
    │ INPUT   │      │PARSE     │      │ROUTE        │
    │         │─────▶│COMMAND   │─────▶│COMMAND      │
    │fgets()  │      │          │      │             │
    └─────────┘      └──────────┘      └──────┬──────┘
                          ▲                     │
                          │                     │
                    [Command Struct]            │
                          ▲                     │
                          │        ┌────────────┼────────────┐
                          │        │            │            │
                          │        ▼            ▼            ▼
                    ┌─────┴──┐  ┌──────┐  ┌──────┐  ┌──────────────┐
                    │PARSER  │  │CHECK │  │EXEC  │  │EXEC          │
                    │.c      │  │BUILTIN │  │FORE │  │BACK          │
                    └────────┘  │COMMANDS│  │GRND │  │GROUND        │
                               └──┬───┘  └──┬──┘  └──┬─────────────┘
                                  │         │       │
                          ┌────────┴─┐      │       │
                          │           │      │       │
                   EXECUTES          fork() fork()  │
                   DIRECTLY          exec() exec()  │
                          │           │       │      │
                    cd, help          │       │      │
                    ps, jobs          │       ▼      ▼
                    kill, etc     ┌────────────────────────┐
                                  │ PROCESS EXECUTION      │
                                  │ - Parent waits         │
                                  │ - Child terminates     │
                                  │ - Parent continues     │
                                  └────────────────────────┘
                                           │
                                ┌──────────┼──────────┐
                                │          │          │
                                ▼          ▼          ▼
                        ┌──────────┐  ┌──────┐  ┌──────────┐
                        │PROCESS   │  │SCHE  │  │BACK      │
                        │MANAGER   │  │DULER │  │GROUND    │
                        │- Add     │  │- Queue│ │HANDLER   │
                        │- Track   │  │- Order│ │- Track   │
                        │- Display │  │- Mgmt │ │- Jobs    │
                        └──────────┘  └──────┘  └──────────┘
                                │
                                ▼
                        ┌──────────────────┐
                        │ DISPLAY NEXT     │
                        │ PROMPT           │
                        └──────────────────┘
```

---

## 2. Module Dependency Graph

```
main.c (Entry Point)
  │
  ├── Includes & Uses:
  │   ├── command_parser.h
  │   │   └── Parses input → Command struct
  │   │       └── Used by: execution_engine
  │   │
  │   ├── execution_engine.h
  │   │   ├── fork() → Creates process
  │   │   ├── execvp() → Runs command
  │   │   └── Uses: process_manager, scheduler, background_handler
  │   │
  │   ├── process_manager.h
  │   │   └── Tracks all processes
  │   │       └── Used by: execution_engine
  │   │
  │   ├── scheduler.h
  │   │   └── Manages process queue
  │   │       └── Used by: execution_engine
  │   │
  │   └── background_handler.h
  │       └── Tracks background jobs
  │           └── Used by: execution_engine

Dependencies (What includes what):
  main.c ──┬─→ command_parser.h ──┐
           ├─→ process_manager.h  ├─→ No other includes
           ├─→ scheduler.h        ├─→ (No internal includes)
           ├─→ execution_engine.h ┤
           └─→ background_handler.h┘
                    │
                    └─→ Uses execution_engine.c and
                        communicates with other modules
```

---

## 3. Data Flow: User Input → Command Execution

```
USER INPUT
    │
    ▼
┌─────────────────────────────────┐
│ fgets(input, buffer, stdin)     │
│ "ls -la &"                      │
└──────────────┬──────────────────┘
               │
               ▼
┌─────────────────────────────────┐
│ parse_command(input)            │
│ - Check for & at end            │
│ - Check for | and < >           │
│ - Split by spaces               │
└──────────────┬──────────────────┘
               │
               ▼
┌─────────────────────────────────┐
│ Command struct created:         │
│ {                               │
│   command: "ls"                 │
│   args: ["ls", "-la"]           │
│   is_background: 1              │
│   is_pipe: 0                    │
│   is_redirection: 0             │
│ }                               │
└──────────────┬──────────────────┘
               │
               ▼
┌─────────────────────────────────┐
│ Is it built-in?                 │
│ (cd, help, ps, jobs, etc)       │
└────┬──────────────────────┬─────┘
     │ YES                  │ NO
     │                      │
     ▼                      ▼
 EXECUTE            ┌──────────────────┐
 DIRECTLY           │ Is is_background │
 (No fork)          │ set to 1?         │
     │              └────┬──────────┬───┘
     │                   │ YES      │ NO
     │                   │          │
     │                   ▼          ▼
     │           ┌────────────┐  ┌──────────────┐
     │           │execute_    │  │execute_      │
     │           │background()│  │foreground()  │
     │           └──┬─────────┘  └──────┬───────┘
     │              │                   │
     │              ▼                   ▼
     │          fork()              fork()
     │           │                   │
     │      ┌────┴────┐          ┌───┴────┐
     │      │ CHILD   │ PARENT   │ CHILD  │ PARENT
     │      ▼         ▼          ▼        ▼
     │   execvp()  return     execvp() waitpid()
     │     │       immediately  │      (BLOCKS)
     │     │       (continue)   │
     │     ▼       │             ▼      │
     │   RUNNING   │           RUNNING  │
     │     │       │             │      │
     │     └──────────────┬──────┘      │
     │                    │             │
     │                    ▼             │
     │            add_process()         │
     │            schedule_process()    │
     │            add_background_job()  │
     │                    │             │
     │                    ▼             │
     └──────────┬─────────────────┬─────┘
                │                 │
                └────────┬────────┘
                         │
                         ▼
            ┌──────────────────────┐
            │ free_command(cmd)    │
            │ Clean up memory      │
            └──────────────────────┘
                         │
                         ▼
            ┌──────────────────────┐
            │ Display next prompt  │
            │ minishell>           │
            └──────────────────────┘
```

---

## 4. Process Lifecycle in Mini Shell

```
SHELL STARTUP
    │
    ▼
Initialize all modules:
├── init_process_manager()
├── init_scheduler(FCFS)
└── init_background_handler()
    │
    ▼
┌─────────────────────────────────────┐
│         SHELL MAIN LOOP             │
│       (Repeats until exit)          │
└──────────────┬──────────────────────┘
               │
        ┌──────┴──────┐
        │             │
        ▼             ▼
    Check for      Read user
    completed      input from
    background     prompt
    processes
        │             │
        ▼             ▼
    Parse command ──┐
                    │
                    ▼
            ┌──────────────────┐
            │ Is Built-in?     │
            └────┬─────┬───┬───┘
                 │     │   │
            ┌────┼─────┼───┼──────────────┐
            │    │     │   │              │
            ▼    ▼     ▼   ▼              ▼
           cd  help  ps  kill           exit
            │    │     │    │              │
            ▼    ▼     ▼    ▼              ▼
         Direct Execute                 LOOP ENDS
         Execution
            │
            └─────────────────┬──────────┐
                              │          │
                       ┌──────┴───┐  ┌───┴─────┐
                       │          │  │         │
                       ▼          ▼  ▼         ▼
                    ForeGnd   BackGnd    Check
                    Process   Process    Queue
                       │          │       │
                   fork+         fork   schedule
                   wait        (no wait) process
                       │          │       │
                  Parent     Parent  Add to
                  BLOCKS   Continues queue
                   │          │       │
                   ▼          ▼       ▼
              Track in    Track in  Track in
              Process     Process   Scheduler
              Manager     Manager
                          and
                          Background
                          Handler
                           │
                           ▼
                      ┌──────────────┐
                      │ All info     │
                      │ recorded,    │
                      │ show prompt  │
                      └──────────────┘
                           │
                           ▼
                      LOOP CONTINUES
                      (Go to top)


SHELL SHUTDOWN
    │
    ▼
Free all resources
    │
    ▼
Exit Program
```

---

## 5. Command Parsing Detailed Flow

```
INPUT: "sleep 100 &"
       ↓
┌──────────────────────────────┐
│ Check last character         │
│ "sleep 100 &"               │
│           ↑                  │
│         HERE                │
└────┬─────────────────────────┘
     │
     └─→ Is it '&'? YES
         │
         └─→ is_background = 1
             Remove from string
             "sleep 100"
             │
             ▼
┌──────────────────────────────┐
│ Check for pipe "|"           │
│ "sleep 100"                 │
│ No "|" found                │
└────┬─────────────────────────┘
     │
     └─→ is_pipe = 0
         │
         ▼
┌──────────────────────────────┐
│ Check for redirection "<>"   │
│ "sleep 100"                 │
│ No ">" or "<" found         │
└────┬─────────────────────────┘
     │
     └─→ is_redirection = 0
         │
         ▼
┌──────────────────────────────┐
│ Split by spaces              │
│ "sleep 100"                 │
│ └─→ ["sleep", "100"]        │
└────┬─────────────────────────┘
     │
     ▼
RESULT:
{
  command: "sleep"
  args: ["sleep", "100", NULL]
  arg_count: 2
  is_background: 1
  is_pipe: 0
  is_redirection: 0
}
```

---

## 6. Fork & Exec Memory Model

```
BEFORE FORK:
┌────────────────────┐
│   Parent Process   │
│   (Shell - PID 1)  │
│                    │
│  Code              │
│  Variables         │
│  stdin/out/err     │
│  Open Files        │
└────────────────────┘

                  fork() call
                      │
                      ▼
            ┌──────────────────┐
            │ Child PID = 0    │
            │ (Execute here)   │
            └──────────────────┘

AFTER FORK:
┌────────────────────┐         ┌────────────────────┐
│   Parent Process   │         │   Child Process    │
│   (Shell - PID 1)  │         │   (PID 1234)       │
│                    │         │                    │
│  Code              │         │  Code (COPY)       │
│  Variables         │         │  Variables (COPY)  │
│  stdin/out/err     │         │  stdin/out/err(sh'd)│
│  Open Files        │         │  Open Files(share)  │
│  ├─ waitpid()      │         │  │                 │
│  │  BLOCKS HERE    │         │  ├─ execvp()       │
│  │  waiting for    │         │  │  REPLACES SELF  │
│  │  child to       │         │  │  with new prog  │
│  │  finish         │         │  │                 │
│  └─ Continue       │         │  └─ NEVER RETURNS  │
│     (after child   │         │     unless error   │
│     exits)         │         │                    │
└────────────────────┘         └────────────────────┘

                    execvp() IN CHILD
                          │
                          ▼
                  ┌─────────────────┐
                  │ New Program     │
                  │ (e.g., "ls")    │
                  │                 │
                  │ Same:           │
                  │ - PID (1234)    │
                  │ - stdin/out     │
                  │ - Open files    │
                  │                 │
                  │ Replaced:       │
                  │ - Code          │
                  │ - Variables     │
                  │ - Instruction   │
                  │   pointer       │
                  └─────────────────┘
                          │
                          ▼
                  Program runs until
                  completion, then
                  process exits
                          │
                          ▼
                  Parent's waitpid()
                  returns with status
```

---

## 7. Background Job Processing

```
USER COMMAND
    │
    ├─ Foreground: "ls"
    │     │
    │     ├─ fork()
    │     ├─ execvp("ls")
    │     └─ waitpid() ← PARENT BLOCKS
    │          │
    │          └─ Continue after done
    │
    └─ Background: "sleep 100 &"
          │
          ├─ fork()
          ├─ execvp("sleep")
          └─ Parent returns IMMEDIATELY
               │
               ▼
          ┌─────────────────────┐
          │ Add to tracking:    │
          │                     │
          │ process_manager:    │
          │ {                   │
          │  pid: 5678,         │
          │  command: "sleep..", │
          │  is_running: 1,     │
          │  is_background: 1   │
          │ }                   │
          │                     │
          │ background_handler: │
          │ {                   │
          │  pid: 5678,         │
          │  command: "sleep..", │
          │  job_id: 1,         │
          │  status: RUNNING    │
          │ }                   │
          │                     │
          │ scheduler:          │
          │ queue += process    │
          └─────────────────────┘
               │
               ▼
          ┌──────────────────┐
          │ Show: [Job 1]    │
          │       [5678]     │
          │ "sleep 100"      │
          └──────────────────┘
               │
               ▼
          Parent continues
          accepting new input
               │
               ▼
          Meanwhile, child
          "sleep 100" runs
          for 100 seconds
               │
               (after ~100 sec)
               ▼
          Child terminates
               │
               ▼
          check_background_processes()
          (during next iteration)
          calls waitpid() with WNOHANG
               │
               ▼
          Detects termination,
          updates status:
          job_id: 1
          status: DONE
               │
               ▼
          ┌──────────────────┐
          │ Print:           │
          │ "[Job 1]         │
          │  Process 5678    │
          │  terminated"     │
          └──────────────────┘
```

---

## 8. Module Interaction Example: "ls -la &"

```
Input: "ls -la &"
       │
       ├─────────────────────────────────────┐
       │ 1. COMMAND PARSER                   │
       │    parse_command("ls -la &")        │
       │    Result:                          │
       │    {                                │
       │      command: "ls"                  │
       │      args: ["ls", "-la"]            │
       │      is_background: 1               │
       │    }                                │
       └────────────┬────────────────────────┘
                    │
                    ├─────────────────────────────────────┐
                    │ 2. EXECUTION ENGINE                 │
                    │    execute_background(cmd)         │
                    │                                    │
                    │    fork() → pid = 1234             │
                    │    Child: execvp("ls", ...)        │
                    │    Parent: return 1234             │
                    └────────────┬────────────────────────┘
                                 │
                                 ├─────────────────────────────────────┐
                                 │ 3. PROCESS MANAGER                  │
                                 │    add_process(1234, "ls -la", 1)  │
                                 │                                    │
                                 │    process_table[0] =              │
                                 │    {                               │
                                 │      pid: 1234                     │
                                 │      command: "ls -la"             │
                                 │      is_running: 1                 │
                                 │      is_background: 1              │
                                 │    }                               │
                                 └────────────┬────────────────────────┘
                                              │
                                              ├─────────────────────────────────────┐
                                              │ 4. SCHEDULER                        │
                                              │    schedule_process(1234, "ls..")  │
                                              │                                    │
                                              │    queue[0] =                      │
                                              │    {                               │
                                              │      pid: 1234                     │
                                              │      command: "ls -la"             │
                                              │      priority: 0                   │
                                              │    }                               │
                                              └────────────┬────────────────────────┘
                                                           │
                                                           ├─────────────────────────────────────┐
                                                           │ 5. BACKGROUND HANDLER              │
                                                           │    add_background_process(1234)    │
                                                           │                                    │
                                                           │    bg_processes[0] =               │
                                                           │    {                               │
                                                           │      pid: 1234                     │
                                                           │      command: "ls -la"             │
                                                           │      job_id: 1                     │
                                                           │      status: RUNNING               │
                                                           │    }                               │
                                                           │                                    │
                                                           │    Return: job_id = 1              │
                                                           └────────────┬────────────────────────┘
                                                                        │
                                                                        ▼
                                                        ┌───────────────────────┐
                                                        │ Display:              │
                                                        │ [Background] [1234]   │
                                                        │ ls -la                │
                                                        │ [Job 1]               │
                                                        │                       │
                                                        │ Shell shows prompt    │
                                                        │ minishell>            │
                                                        └───────────────────────┘
```

---

## 9. System Calls Timeline

```
TIME →

Shell Process (PID 100)
│
├─ Reading input
│
├─ fork() called
│  │
│  ├─ Child Created (PID 1234)
│  │  │
│  │  └─ execvp("ls")
│  │     │
│  │     ├─ Load "ls" program
│  │     ├─ Replace process image
│  │     ├─ Execute "ls"
│  │     │  ├─ List files
│  │     │  ├─ Print output
│  │     │  └─ Get exit status
│  │     │
│  │     └─ exit() - Process terminates
│  │
│  └─ Child Exits → Shell Notified
│
├─ (Back in parent/shell)
├─ Check for completed children
├─ Update process status
├─ Store results
└─ Display next prompt


Timeline for FOREGROUND process:
├─ fork()
├─ Wait ← SHELL BLOCKED HERE
│         (Child running)
│         └─ ls executes
│           └─ Child exits
├─ waitpid() returns
└─ Continue

Timeline for BACKGROUND process:
├─ fork()
├─ Return immediately ← SHELL CONTINUES
│ (Child running)      (Reading next command)
│ └─ sleep 100 running
│   └─ After 100 sec: exits
└─ Later detected via WNOHANG check
```

---

## 10. Complete Architecture Summary

```
┌────────────────────────────────────────────────────────────────────┐
│                          MINISHELL                                 │
│                                                                    │
│  ┌─────────┐ ┌──────────┐ ┌────────────┐ ┌────────┐ ┌────────────┐│
│  │COMMAND  │ │EXECUTION │ │PROCESS     │ │SCHEDULER │BACKGROUND  ││
│  │PARSER   │ │ENGINE    │ │MANAGER     │ │          │HANDLER     ││
│  │         │ │          │ │            │ │          │            ││
│  │• Parse  │ │• fork()  │ │• Track     │ │• Queue   │• Job IDs   ││
│  │  input  │ │• execvp()│ │• Status    │ │• Order   │• Track     ││
│  │• Detect │ │• wait()  │ │• Display   │ │• Manage  │  jobs     ││
│  │  &, |,> │ │• Check bg│ │• Count     │ │• Display │• Check     ││
│  │• Extract│ │  jobs    │ │• Kill      │ │  queue   │  status    ││
│  │  cmd    │ │          │ │            │ │          │            ││
│  └────┬────┘ └────┬─────┘ └─────┬──────┘ └────┬─────┘ └────┬──────┘│
│       │           │             │             │            │       │
│       └───────────┼─────────────┼─────────────┼────────────┘       │
│                   │             │             │                    │
│                   └─────────────┼─────────────┘                    │
│                                 │                                  │
│                      ┌──────────┴──────────┐                       │
│                      │   MAIN SHELL LOOP   │                       │
│                      │                     │                       │
│                      │  while(running) {   │                       │
│                      │  • Read input       │                       │
│                      │  • Parse command    │                       │
│                      │  • Route command    │                       │
│                      │  • Execute          │                       │
│                      │  • Track results    │                       │
│                      │  }                  │                       │
│                      └─────────────────────┘                       │
│                                                                    │
│  System Calls Used:                                               │
│  ├─ fork()    - Create child process                             │
│  ├─ execvp()  - Execute command                                  │
│  ├─ waitpid() - Wait for child                                   │
│  ├─ chdir()   - Change directory                                 │
│  ├─ signal()  - Signal handling                                  │
│  └─ kill()    - Terminate process                                │
│                                                                    │
│  Data Structures:                                                │
│  ├─ Command  - Parsed input                                      │
│  ├─ Process  - Process information                               │
│  ├─ QueueNode - Scheduled process                                │
│  └─ BackgroundProcess - Background job                           │
│                                                                    │
│  Global State:                                                    │
│  ├─ process_table[]  - All processes                             │
│  ├─ queue[]          - Scheduler queue                           │
│  ├─ bg_processes[]   - Background jobs                           │
│  └─ shell_running    - Loop control                              │
│                                                                    │
└────────────────────────────────────────────────────────────────────┘
```

---

## Key Points

1. **Modular Design**: Each module has single responsibility
2. **Clear Separation**: Each .h defines interface, .c implements
3. **Data Structures**: Command, Process, QueueNode, BackgroundProcess
4. **System Calls**: fork(), execvp(), waitpid(), chdir(), signal(), kill()
5. **Process Management**: Foreground (blocks), Background (continues)
6. **Scheduling**: FCFS queue management
7. **Job Tracking**: Process manager + Background handler
8. **Error Handling**: Validation at each step

All these components work together to create a functional shell! 🐧
