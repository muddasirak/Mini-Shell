#ifndef EXECUTION_ENGINE_H
#define EXECUTION_ENGINE_H

#include <sys/types.h>
#include "command_parser.h"

/**
 * Execute a command using fork() and exec()
 * 
 * @param cmd: The Command structure to execute
 * @return: PID of created process, -1 on error
 */
pid_t execute_command(Command cmd);

/**
 * Execute a command in foreground (wait for completion)
 * 
 * @param cmd: The Command structure to execute
 * @return: Exit status of the process
 */
int execute_foreground(Command cmd);

/**
 * Execute a command in background (don't wait)
 * 
 * @param cmd: The Command structure to execute
 * @return: PID of created process, -1 on error
 */
pid_t execute_background(Command cmd);

/**
 * Check for completed background processes
 */
void check_background_processes();

/**
 * Wait for a specific process to complete
 * 
 * @param pid: Process ID to wait for
 * @return: Exit status of process
 */
int wait_for_process(pid_t pid);

/**
 * Build command string from Command structure
 * 
 * @param cmd: The Command structure
 * @return: Formatted command string
 */
char* build_command_string(Command cmd);

/**
 * Result of a piped command execution
 */
typedef struct {
    pid_t left_pid;
    pid_t right_pid;
    int exit_status;
} PipeResult;

/**
 * Execute two commands connected with pipe() system call
 *
 * @param cmd: The Command structure with is_pipe set
 * @return: PipeResult with PIDs and exit status
 */
PipeResult execute_pipe(Command cmd);

#endif
