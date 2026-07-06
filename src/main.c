#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#include "command_parser.h"
#include "process_manager.h"
#include "scheduler.h"
#include "execution_engine.h"
#include "background_handler.h"

#define SHELL_PROMPT "minishell> "
#define INPUT_BUFFER_SIZE 256

// Global variables for signal handling
static int shell_running = 1;

/**
 * Signal handler for CTRL+C
 */
void signal_handler(int signum) {
    (void)signum;
    printf("\n\nUse 'exit' command to quit the shell\n");
    printf(SHELL_PROMPT);
    fflush(stdout);
}

/**
 * Display shell welcome message
 */
void display_welcome() {
    printf("\n");
    printf("╔══════════════════════════════════════╗\n");
    printf("║    Mini Linux Shell with Scheduler   ║\n");
    printf("║          CSE 204L - OS Lab           ║\n");
    printf("╚══════════════════════════════════════╝\n");
    printf("\nType 'help' for available commands\n\n");
}

/**
 * Display help menu
 */
void display_help() {
    printf("\n==================== Available Commands ====================\n");
    printf("BASIC COMMANDS:\n");
    printf("  pwd              - Print current working directory\n");
    printf("  cd <path>        - Change directory\n");
    printf("  ls               - List directory contents\n");
    printf("  echo <text>      - Print text\n");
    printf("\nSHELL COMMANDS:\n");
    printf("  ps               - Display all processes\n");
    printf("  jobs             - Display background jobs\n");
    printf("  fg <job_id>      - Bring job to foreground (not fully implemented)\n");
    printf("  bg <job_id>      - Continue job in background (not fully implemented)\n");
    printf("  kill <pid>       - Terminate a process by PID\n");
    printf("  clear            - Clear the screen\n");
    printf("  scheduler        - Display scheduler queue\n");
    printf("  scheduler fcfs   - Switch to FCFS scheduling\n");
    printf("  scheduler rr     - Switch to Round Robin scheduling\n");
    printf("  help             - Show this help message\n");
    printf("  exit             - Exit the shell\n");
    printf("\nADVANCED FEATURES:\n");
    printf("  Use '&' at end   - Execute command in background\n");
    printf("  Use '|' (pipe)   - Pipe commands together\n");
    printf("  Use '>' (output) - Redirect output to file\n");
    printf("  Use '<' (input)  - Redirect input from file\n");
    printf("\nEXAMPLES:\n");
    printf("  minishell> ls -la\n");
    printf("  minishell> sleep 100 &\n");
    printf("  minishell> echo 'Hello' > output.txt\n");
    printf("=============================================================\n\n");
}

/**
 * Execute built-in shell commands
 */
int execute_builtin(Command cmd) {
    if (strcmp(cmd.command, "help") == 0) {
        display_help();
        return 1;
    }
    
    if (strcmp(cmd.command, "exit") == 0) {
        printf("Exiting shell...\n");
        shell_running = 0;
        return 1;
    }
    
    if (strcmp(cmd.command, "clear") == 0) {
        system("clear");
        return 1;
    }
    
    if (strcmp(cmd.command, "ps") == 0) {
        display_all_processes();
        return 1;
    }
    
    if (strcmp(cmd.command, "jobs") == 0) {
        update_background_status();
        display_background_processes();
        return 1;
    }
    
    if (strcmp(cmd.command, "scheduler") == 0) {
        if (cmd.arg_count > 1) {
            if (strcmp(cmd.args[1], "fcfs") == 0) {
                set_scheduler_algorithm(FCFS);
            } else if (strcmp(cmd.args[1], "rr") == 0 ||
                       strcmp(cmd.args[1], "roundrobin") == 0) {
                set_scheduler_algorithm(ROUND_ROBIN);
            } else {
                printf("Usage: scheduler [fcfs|rr]\n");
            }
        }
        display_queue();
        return 1;
    }

    if (strcmp(cmd.command, "pwd") == 0) {
        char cwd[512];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            printf("%s\n", cwd);
        } else {
            perror("pwd failed");
        }
        return 1;
    }
    
    if (strcmp(cmd.command, "kill") == 0) {
        if (cmd.arg_count > 1) {
            pid_t target_pid = atoi(cmd.args[1]);
            if (kill_process(target_pid)) {
                printf("Process %d terminated\n", target_pid);
            } else {
                printf("Failed to kill process %d\n", target_pid);
            }
        } else {
            printf("Usage: kill <pid>\n");
        }
        return 1;
    }
    
    if (strcmp(cmd.command, "cd") == 0) {
        if (cmd.arg_count > 1) {
            if (chdir(cmd.args[1]) != 0) {
                perror("cd failed");
            }
        } else {
            // Change to home directory
            chdir(getenv("HOME"));
        }
        return 1;
    }
    
    return 0;  // Not a built-in command
}

/**
 * Main shell loop
 */
void shell_loop() {
    char input[INPUT_BUFFER_SIZE];
    Command cmd;
    pid_t pid;
    
    while (shell_running) {
        // Check for completed background processes
        check_background_processes();
        update_background_status();
        
        // Display prompt
        printf(SHELL_PROMPT);
        fflush(stdout);
        
        // Read input
        if (fgets(input, sizeof(input), stdin) == NULL) {
            continue;
        }
        
        // Remove newline
        input[strcspn(input, "\n")] = 0;
        
        // Skip empty input
        if (strlen(input) == 0) {
            continue;
        }
        
        // Parse command
        cmd = parse_command(input);
        
        // Skip if no command
        if (cmd.command == NULL) {
            continue;
        }
        
        // Check for built-in commands
        if (execute_builtin(cmd)) {
            free_command(cmd);
            continue;
        }
        
        // Execute external command
        if (cmd.is_pipe) {
            char pipe_label[512];
            snprintf(pipe_label, sizeof(pipe_label), "%s | %s",
                     cmd.command, cmd.pipe_command ? cmd.pipe_command : "");

            PipeResult pipe_result = execute_pipe(cmd);
            if (pipe_result.left_pid > 0) {
                add_process(pipe_result.left_pid, pipe_label, 0);
                schedule_process(pipe_result.left_pid, pipe_label);
            }
            if (pipe_result.right_pid > 0) {
                add_process(pipe_result.right_pid, pipe_label, 0);
                schedule_process(pipe_result.right_pid, pipe_label);
                int status = wait_for_process(pipe_result.left_pid);
                update_process_status(pipe_result.left_pid, status);
                remove_from_queue(pipe_result.left_pid);

                status = wait_for_process(pipe_result.right_pid);
                update_process_status(pipe_result.right_pid, status);
                remove_from_queue(pipe_result.right_pid);
            }
        } else if (cmd.is_background) {
            pid = execute_background(cmd);
            if (pid > 0) {
                add_process(pid, build_command_string(cmd), 1);
                schedule_process(pid, build_command_string(cmd));
                int job_id = add_background_process(pid, build_command_string(cmd));
                printf("[Job %d]\n", job_id);
            }
        } else {
            pid = execute_command(cmd);
            if (pid > 0) {
                add_process(pid, build_command_string(cmd), 0);
                schedule_process(pid, build_command_string(cmd));
                int status = wait_for_process(pid);
                update_process_status(pid, status);
                remove_from_queue(pid);
            }
        }
        
        free_command(cmd);
    }
}

/**
 * Main function
 */
int main() {
    // Set up signal handler for CTRL+C
    signal(SIGINT, signal_handler);
    
    // Initialize modules
    init_process_manager();
    init_scheduler(FCFS);
    init_background_handler();
    
    // Display welcome message
    display_welcome();
    
    // Start shell loop
    shell_loop();
    
    printf("\nShell terminated\n");
    return 0;
}
