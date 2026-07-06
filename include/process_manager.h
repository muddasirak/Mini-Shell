#ifndef PROCESS_MANAGER_H
#define PROCESS_MANAGER_H

#include <sys/types.h>

#define MAX_PROCESSES 100

/**
 * Structure to hold process information
 */
typedef struct {
    pid_t pid;                  // Process ID
    char command[256];          // Command that was executed
    int is_running;             // 1: running, 0: terminated
    int is_background;          // 1: background, 0: foreground
    int exit_status;            // Exit status of process
} Process;

/**
 * Initialize the process manager
 */
void init_process_manager();

/**
 * Add a new process to the process table
 * 
 * @param pid: Process ID
 * @param command: The command that was executed
 * @param is_background: 1 if background, 0 if foreground
 * @return: 1 on success, 0 on failure
 */
int add_process(pid_t pid, char *command, int is_background);

/**
 * Update process status (mark as terminated)
 * 
 * @param pid: Process ID to update
 * @param exit_status: Exit status of the process
 */
void update_process_status(pid_t pid, int exit_status);

/**
 * Get process by PID
 * 
 * @param pid: Process ID to find
 * @return: Pointer to Process structure, NULL if not found
 */
Process* get_process(pid_t pid);

/**
 * Display all processes
 */
void display_all_processes();

/**
 * Get total number of running processes
 * 
 * @return: Number of running processes
 */
int get_running_process_count();

/**
 * Kill a process
 * 
 * @param pid: Process ID to kill
 * @return: 1 on success, 0 on failure
 */
int kill_process(pid_t pid);

#endif
