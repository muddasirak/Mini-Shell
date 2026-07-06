#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include "../include/execution_engine.h"
#include "../include/command_parser.h"

/**
 * Parse a pipe command string into an argument array (modifies pipe_str in place)
 */
static int parse_pipe_args(char *pipe_str, char *args[], int max_args) {
    char *token, *saveptr;
    int argc = 0;

    token = strtok_r(pipe_str, " \t", &saveptr);
    while (token != NULL && argc < max_args - 1) {
        args[argc++] = token;
        token = strtok_r(NULL, " \t", &saveptr);
    }

    args[argc] = NULL;
    return argc;
}

/**
 * Build command string for display
 */
char* build_command_string(Command cmd) {
    static char command_str[512];
    strcpy(command_str, cmd.command);
    
    for (int i = 1; i < cmd.arg_count; i++) {
        strcat(command_str, " ");
        strcat(command_str, cmd.args[i]);
    }
    
    return command_str;
}

/**
 * Execute a command using fork and exec
 */
pid_t execute_command(Command cmd) {
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork() failed");
        return -1;
    }
    
    if (pid == 0) {
        // Child process
        // Execute the command
        if (execvp(cmd.command, cmd.args) == -1) {
            perror("execvp() failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        printf("[%d] %s\n", pid, build_command_string(cmd));
    }
    
    return pid;
}

/**
 * Execute command in foreground
 */
int execute_foreground(Command cmd) {
    pid_t pid = execute_command(cmd);
    
    if (pid == -1) {
        return -1;
    }
    
    // Wait for child process
    int status;
    waitpid(pid, &status, 0);
    
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    
    return -1;
}

/**
 * Execute command in background
 */
pid_t execute_background(Command cmd) {
    pid_t pid = fork();
    
    if (pid == -1) {
        perror("fork() failed");
        return -1;
    }
    
    if (pid == 0) {
        // Child process - execute in background
        if (execvp(cmd.command, cmd.args) == -1) {
            perror("execvp() failed");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        printf("[Background] [%d] %s\n", pid, build_command_string(cmd));
    }
    
    return pid;
}

/**
 * Check for completed background processes
 */
void check_background_processes() {
    int status;
    pid_t wpid;
    
    // WNOHANG: don't wait, return immediately
    while ((wpid = waitpid(-1, &status, WNOHANG)) > 0) {
        printf("\nBackground process [%d] terminated\n", wpid);
    }
}

/**
 * Wait for a specific process
 */
int wait_for_process(pid_t pid) {
    int status;
    
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid() failed");
        return -1;
    }
    
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    
    return -1;
}

/**
 * Execute two commands connected with pipe() system call
 */
PipeResult execute_pipe(Command cmd) {
    PipeResult result = {-1, -1, -1};
    int pipefd[2];
    pid_t pid1, pid2;
    char pipe_copy[MAX_COMMAND_LENGTH];
    char *pipe_args[MAX_ARGS];
    int pipe_argc;

    if (cmd.command == NULL || cmd.pipe_command == NULL) {
        fprintf(stderr, "pipe: invalid command\n");
        return result;
    }

    strncpy(pipe_copy, cmd.pipe_command, MAX_COMMAND_LENGTH - 1);
    pipe_copy[MAX_COMMAND_LENGTH - 1] = '\0';
    pipe_argc = parse_pipe_args(pipe_copy, pipe_args, MAX_ARGS);

    if (pipe_argc == 0) {
        fprintf(stderr, "pipe: missing second command\n");
        return result;
    }

    if (pipe(pipefd) == -1) {
        perror("pipe() failed");
        return result;
    }

    pid1 = fork();
    if (pid1 == -1) {
        perror("fork() failed");
        close(pipefd[0]);
        close(pipefd[1]);
        return result;
    }

    if (pid1 == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO);
        close(pipefd[1]);
        if (execvp(cmd.command, cmd.args) == -1) {
            perror("execvp() failed");
            exit(EXIT_FAILURE);
        }
    }

    pid2 = fork();
    if (pid2 == -1) {
        perror("fork() failed");
        close(pipefd[0]);
        close(pipefd[1]);
        waitpid(pid1, NULL, 0);
        return result;
    }

    if (pid2 == 0) {
        close(pipefd[1]);
        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);
        if (execvp(pipe_args[0], pipe_args) == -1) {
            perror("execvp() failed");
            exit(EXIT_FAILURE);
        }
    }

    close(pipefd[0]);
    close(pipefd[1]);

    printf("[Pipe] [%d | %d] %s | %s\n",
           pid1, pid2, build_command_string(cmd), cmd.pipe_command);

    result.left_pid = pid1;
    result.right_pid = pid2;

    return result;
}
