#ifndef BACKGROUND_HANDLER_H
#define BACKGROUND_HANDLER_H

#include <sys/types.h>

#define MAX_BG_PROCESSES 50

/**
 * Structure to hold background process information
 */
typedef struct {
    pid_t pid;
    char command[256];
    int job_id;                 // Job number for display
    int status;                 // 0: running, 1: stopped, 2: done
} BackgroundProcess;

/**
 * Initialize background process handler
 */
void init_background_handler();

/**
 * Add a background process
 * 
 * @param pid: Process ID
 * @param command: The command executed
 * @return: Job ID assigned
 */
int add_background_process(pid_t pid, char *command);

/**
 * Display all background processes
 */
void display_background_processes();

/**
 * Check status of all background processes
 */
void update_background_status();

/**
 * Remove a background process from list
 * 
 * @param job_id: Job ID to remove
 * @return: 1 on success, 0 if not found
 */
int remove_background_process(int job_id);

/**
 * Get background process by job ID
 * 
 * @param job_id: Job ID to find
 * @return: Pointer to BackgroundProcess, NULL if not found
 */
BackgroundProcess* get_background_process(int job_id);

/**
 * Get total number of background processes
 * 
 * @return: Number of background processes
 */
int get_bg_process_count();

#endif
