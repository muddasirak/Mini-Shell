#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "../include/background_handler.h"

// Global background process list
static BackgroundProcess bg_processes[MAX_BG_PROCESSES];
static int bg_count = 0;
static int next_job_id = 1;

/**
 * Initialize background handler
 */
void init_background_handler() {
    bg_count = 0;
    next_job_id = 1;
    
    for (int i = 0; i < MAX_BG_PROCESSES; i++) {
        bg_processes[i].pid = -1;
        bg_processes[i].job_id = -1;
        bg_processes[i].status = 0;
    }
}

/**
 * Add a background process
 */
int add_background_process(pid_t pid, char *command) {
    if (bg_count >= MAX_BG_PROCESSES) {
        printf("Error: Background process list is full\n");
        return -1;
    }
    
    bg_processes[bg_count].pid = pid;
    bg_processes[bg_count].job_id = next_job_id;
    strncpy(bg_processes[bg_count].command, command, 255);
    bg_processes[bg_count].status = 0;  // Running
    
    bg_count++;
    return next_job_id++;
}

/**
 * Display all background processes
 */
void display_background_processes() {
    printf("\n================== Background Jobs ==================\n");
    printf("%-8s %-10s %-30s %-15s\n", "Job", "PID", "Command", "Status");
    printf("=====================================================\n");
    
    int has_jobs = 0;
    for (int i = 0; i < bg_count; i++) {
        if (bg_processes[i].pid != -1) {
            has_jobs = 1;
            const char *status_str;
            if (bg_processes[i].status == 0) {
                status_str = "Running";
            } else if (bg_processes[i].status == 1) {
                status_str = "Stopped";
            } else {
                status_str = "Done";
            }
            
            printf("%-8d %-10d %-30s %-15s\n",
                bg_processes[i].job_id,
                bg_processes[i].pid,
                bg_processes[i].command,
                status_str);
        }
    }
    
    if (!has_jobs) {
        printf("No background jobs\n");
    }
    printf("=====================================================\n\n");
}

/**
 * Update background process status
 */
void update_background_status() {
    int status;
    
    for (int i = 0; i < bg_count; i++) {
        if (bg_processes[i].pid != -1 && bg_processes[i].status == 0) {
            // Check if process has terminated (non-blocking)
            pid_t wpid = waitpid(bg_processes[i].pid, &status, WNOHANG);
            
            if (wpid == bg_processes[i].pid) {
                // Process has terminated
                bg_processes[i].status = 2;  // Done
                printf("\n[Job %d] Process %d terminated\n", 
                       bg_processes[i].job_id, bg_processes[i].pid);
            }
        }
    }
}

/**
 * Remove background process from list
 */
int remove_background_process(int job_id) {
    for (int i = 0; i < bg_count; i++) {
        if (bg_processes[i].job_id == job_id) {
            for (int j = i; j < bg_count - 1; j++) {
                bg_processes[j] = bg_processes[j + 1];
            }
            bg_count--;
            return 1;
        }
    }
    return 0;
}

/**
 * Get background process by job ID
 */
BackgroundProcess* get_background_process(int job_id) {
    for (int i = 0; i < bg_count; i++) {
        if (bg_processes[i].job_id == job_id) {
            return &bg_processes[i];
        }
    }
    return NULL;
}

/**
 * Get count of background processes
 */
int get_bg_process_count() {
    return bg_count;
}
