#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include "../include/process_manager.h"

// Global process table
static Process process_table[MAX_PROCESSES];
static int process_count = 0;

/**
 * Initialize process manager
 */
void init_process_manager() {
    process_count = 0;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        process_table[i].pid = -1;
        process_table[i].is_running = 0;
    }
}

/**
 * Add a new process to the process table
 */
int add_process(pid_t pid, char *command, int is_background) {
    if (process_count >= MAX_PROCESSES) {
        printf("Error: Process table is full\n");
        return 0;
    }
    
    process_table[process_count].pid = pid;
    strncpy(process_table[process_count].command, command, 255);
    process_table[process_count].is_running = 1;
    process_table[process_count].is_background = is_background;
    process_table[process_count].exit_status = -1;
    process_count++;
    
    return 1;
}

/**
 * Update process status
 */
void update_process_status(pid_t pid, int exit_status) {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].pid == pid) {
            process_table[i].is_running = 0;
            process_table[i].exit_status = exit_status;
            return;
        }
    }
}

/**
 * Get process by PID
 */
Process* get_process(pid_t pid) {
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].pid == pid) {
            return &process_table[i];
        }
    }
    return NULL;
}

/**
 * Display all processes
 */
void display_all_processes() {
    printf("\n======================================\n");
    printf("%-10s %-30s %-15s %-15s\n", "PID", "Command", "Status", "Type");
    printf("======================================\n");
    
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].pid != -1) {
            printf("%-10d %-30s %-15s %-15s\n",
                process_table[i].pid,
                process_table[i].command,
                process_table[i].is_running ? "Running" : "Terminated",
                process_table[i].is_background ? "Background" : "Foreground");
        }
    }
    printf("======================================\n\n");
}

/**
 * Get count of running processes
 */
int get_running_process_count() {
    int count = 0;
    for (int i = 0; i < process_count; i++) {
        if (process_table[i].pid != -1 && process_table[i].is_running) {
            count++;
        }
    }
    return count;
}

/**
 * Kill a process
 */
int kill_process(pid_t pid) {
    if (kill(pid, SIGTERM) == 0) {
        update_process_status(pid, -1);
        return 1;
    }
    return 0;
}
