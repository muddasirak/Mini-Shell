#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/scheduler.h"

// Scheduler queue for processes
typedef struct {
    pid_t pid;
    char command[256];
    int priority;
    int remaining_time;
    int total_time;
    int wait_time;
} QueueNode;

static QueueNode queue[MAX_PROCESSES];
static int queue_size = 0;
static int current_algorithm = FCFS;
static int time_quantum = TIME_QUANTUM;

/**
 * Initialize the scheduler
 */
void init_scheduler(int algorithm) {
    current_algorithm = algorithm;
    queue_size = 0;
    printf("Scheduler initialized with %s\n", 
           algorithm == FCFS ? "FCFS" : "Round Robin");
}

/**
 * Add process to scheduler queue
 */
void schedule_process(pid_t pid, char *command) {
    if (queue_size >= MAX_PROCESSES) {
        printf("Error: Scheduler queue is full\n");
        return;
    }
    
    queue[queue_size].pid = pid;
    strncpy(queue[queue_size].command, command, 255);
    queue[queue_size].priority = queue_size;  // FCFS: first in = higher priority
    queue[queue_size].remaining_time = 10;
    queue[queue_size].total_time = 10;
    queue[queue_size].wait_time = 0;
    
    queue_size++;
}

/**
 * Get next process to execute
 */
pid_t get_next_process() {
    if (queue_size == 0) {
        return -1;
    }

    if (current_algorithm == ROUND_ROBIN) {
        pid_t next_pid = queue[0].pid;

        if (queue[0].remaining_time > time_quantum) {
            queue[0].remaining_time -= time_quantum;
            QueueNode rotated = queue[0];
            for (int i = 0; i < queue_size - 1; i++) {
                queue[i] = queue[i + 1];
            }
            queue[queue_size - 1] = rotated;
        } else {
            for (int i = 0; i < queue_size - 1; i++) {
                queue[i] = queue[i + 1];
            }
            queue_size--;
        }

        return next_pid;
    }

    pid_t next_pid = queue[0].pid;

    for (int i = 0; i < queue_size - 1; i++) {
        queue[i] = queue[i + 1];
    }
    queue_size--;

    return next_pid;
}

/**
 * Display the scheduling queue
 */
void display_queue() {
    printf("\n======= Scheduler Queue (%s) =======\n", get_scheduler_name());
    printf("%-5s %-10s %-30s %-15s\n", "Pos", "PID", "Command", "Remaining");
    printf("======================================\n");
    
    for (int i = 0; i < queue_size; i++) {
        printf("%-5d %-10d %-30s %-15d\n",
            i + 1,
            queue[i].pid,
            queue[i].command,
            queue[i].remaining_time);
    }
    
    if (queue_size == 0) {
        printf("Queue is empty\n");
    }
    printf("======================================\n\n");
}

/**
 * Get scheduler name
 */
char* get_scheduler_name() {
    static char name[50];
    if (current_algorithm == FCFS) {
        strcpy(name, "First Come First Serve (FCFS)");
    } else {
        strcpy(name, "Round Robin");
    }
    return name;
}

/**
 * Update process execution time
 */
void update_process_time(pid_t pid, int time_used) {
    for (int i = 0; i < queue_size; i++) {
        if (queue[i].pid == pid) {
            queue[i].remaining_time -= time_used;
            if (queue[i].remaining_time < 0) {
                queue[i].remaining_time = 0;
            }
            return;
        }
    }
}

/**
 * Remove process from queue
 */
void remove_from_queue(pid_t pid) {
    for (int i = 0; i < queue_size; i++) {
        if (queue[i].pid == pid) {
            for (int j = i; j < queue_size - 1; j++) {
                queue[j] = queue[j + 1];
            }
            queue_size--;
            return;
        }
    }
}

/**
 * Switch scheduling algorithm without clearing the queue
 */
void set_scheduler_algorithm(int algorithm) {
    current_algorithm = algorithm;
    printf("Scheduler switched to %s\n", get_scheduler_name());
}
