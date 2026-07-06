#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <sys/types.h>

#define FCFS 1
#define ROUND_ROBIN 2
#define TIME_QUANTUM 2  // Time quantum in seconds for round robin
#define MAX_PROCESSES 100

/**
 * Structure to hold scheduled process information
 */
typedef struct {
    pid_t pid;
    char command[256];
    int remaining_time;         // For round robin scheduling
    int total_time;             // Total execution time
    int wait_time;              // How long process waited
} ScheduledProcess;

/**
 * Initialize the scheduler with a scheduling algorithm
 * 
 * @param algorithm: FCFS or ROUND_ROBIN
 */
void init_scheduler(int algorithm);

/**
 * Add a process to the scheduler queue
 * 
 * @param pid: Process ID
 * @param command: The command executed
 */
void schedule_process(pid_t pid, char *command);

/**
 * Get next process to execute (for multi-process scheduling)
 * 
 * @return: PID of next process to execute
 */
pid_t get_next_process();

/**
 * Display scheduling queue
 */
void display_queue();

/**
 * Get current scheduling algorithm name
 * 
 * @return: String description of algorithm
 */
char* get_scheduler_name();

/**
 * Update process execution time
 * 
 * @param pid: Process ID
 * @param time_used: Time used by process
 */
void update_process_time(pid_t pid, int time_used);

/**
 * Remove process from scheduling queue
 * 
 * @param pid: Process ID to remove
 */
void remove_from_queue(pid_t pid);

/**
 * Switch scheduling algorithm without clearing the queue
 *
 * @param algorithm: FCFS or ROUND_ROBIN
 */
void set_scheduler_algorithm(int algorithm);

#endif
