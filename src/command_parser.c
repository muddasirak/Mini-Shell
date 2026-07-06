#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/command_parser.h"

/**
 * Trim whitespace from beginning and end of string
 */
static char* trim_string(char *str) {
    char *end;
    
    // Skip leading spaces
    while (*str == ' ' || *str == '\t') {
        str++;
    }
    
    // Skip trailing spaces
    if (*str == 0) {
        return str;
    }
    
    end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t')) {
        end--;
    }
    
    *(end + 1) = 0;
    return str;
}

/**
 * Parse the user input into command structure
 */
Command parse_command(char *input) {
    Command cmd;
    char temp_input[MAX_COMMAND_LENGTH];
    char *token, *saveptr;
    int i = 0;
    
    // Initialize command structure
    cmd.command = NULL;
    cmd.arg_count = 0;
    cmd.is_background = 0;
    cmd.is_pipe = 0;
    cmd.pipe_command = NULL;
    cmd.is_redirection = 0;
    cmd.redirect_file = NULL;
    cmd.redirect_type = 0;
    
    for (i = 0; i < MAX_ARGS; i++) {
        cmd.args[i] = NULL;
    }
    
    // Copy input to temporary buffer
    strncpy(temp_input, input, MAX_COMMAND_LENGTH - 1);
    temp_input[MAX_COMMAND_LENGTH - 1] = '\0';
    
    // Check for background execution (&)
    if (temp_input[strlen(temp_input) - 1] == '&') {
        cmd.is_background = 1;
        temp_input[strlen(temp_input) - 1] = '\0';
    }
    
    // Check for pipe (|)
    char *pipe_pos = strchr(temp_input, '|');
    if (pipe_pos != NULL) {
        cmd.is_pipe = 1;
        *pipe_pos = '\0';
        cmd.pipe_command = malloc(strlen(pipe_pos + 1) + 1);
        strcpy(cmd.pipe_command, trim_string(pipe_pos + 1));
    }
    
    // Check for redirection
    char *redir_pos = strchr(temp_input, '>');
    if (redir_pos != NULL) {
        cmd.is_redirection = 1;
        cmd.redirect_type = 0;  // Output redirection
        *redir_pos = '\0';
        cmd.redirect_file = malloc(strlen(redir_pos + 1) + 1);
        strcpy(cmd.redirect_file, trim_string(redir_pos + 1));
    }
    
    redir_pos = strchr(temp_input, '<');
    if (redir_pos != NULL) {
        cmd.is_redirection = 1;
        cmd.redirect_type = 1;  // Input redirection
        *redir_pos = '\0';
        cmd.redirect_file = malloc(strlen(redir_pos + 1) + 1);
        strcpy(cmd.redirect_file, trim_string(redir_pos + 1));
    }
    
    // Parse command and arguments
    token = strtok_r(temp_input, " \t", &saveptr);
    
    if (token != NULL) {
        cmd.command = malloc(strlen(token) + 1);
        strcpy(cmd.command, token);
        cmd.args[0] = cmd.command;
        cmd.arg_count = 1;
        
        // Parse remaining arguments
        while ((token = strtok_r(NULL, " \t", &saveptr)) != NULL && 
               cmd.arg_count < MAX_ARGS - 1) {
            cmd.args[cmd.arg_count] = malloc(strlen(token) + 1);
            strcpy(cmd.args[cmd.arg_count], token);
            cmd.arg_count++;
        }
        
        // NULL terminate argument list
        cmd.args[cmd.arg_count] = NULL;
    }
    
    return cmd;
}

/**
 * Display parsed command for debugging
 */
void display_command(Command cmd) {
    printf("\n=== Parsed Command ===\n");
    printf("Command: %s\n", cmd.command ? cmd.command : "NULL");
    printf("Arguments: ");
    for (int i = 1; i < cmd.arg_count; i++) {
        printf("%s ", cmd.args[i]);
    }
    printf("\nBackground: %s\n", cmd.is_background ? "YES" : "NO");
    printf("Pipe: %s\n", cmd.is_pipe ? "YES" : "NO");
    if (cmd.pipe_command) {
        printf("Pipe Command: %s\n", cmd.pipe_command);
    }
    printf("Redirection: %s\n", cmd.is_redirection ? "YES" : "NO");
    if (cmd.redirect_file) {
        printf("Redirect File: %s\n", cmd.redirect_file);
        printf("Type: %s\n", cmd.redirect_type == 0 ? "Output (>)" : "Input (<)");
    }
    printf("=====================\n\n");
}

/**
 * Free allocated memory in command structure
 */
void free_command(Command cmd) {
    if (cmd.command) {
        free(cmd.command);
    }
    
    for (int i = 1; i < cmd.arg_count; i++) {
        if (cmd.args[i]) {
            free(cmd.args[i]);
        }
    }
    
    if (cmd.pipe_command) {
        free(cmd.pipe_command);
    }
    
    if (cmd.redirect_file) {
        free(cmd.redirect_file);
    }
}
