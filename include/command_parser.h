#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#define MAX_COMMAND_LENGTH 256
#define MAX_ARGS 64

/**
 * Structure to hold parsed command information
 */
typedef struct {
    char *command;              // The main command name
    char *args[MAX_ARGS];       // Array of arguments
    int arg_count;              // Number of arguments
    int is_background;          // Flag: 1 if & at end, 0 otherwise
    int is_pipe;                // Flag: 1 if pipe exists, 0 otherwise
    char *pipe_command;         // Second command if pipe exists
    int is_redirection;         // Flag: 1 if > or < exists, 0 otherwise
    char *redirect_file;        // Filename for redirection
    int redirect_type;          // 0: output (>), 1: input (<)
} Command;

/**
 * Parse the user input string into a Command structure
 * 
 * @param input: The raw input string from user
 * @return: A Command structure with parsed values
 */
Command parse_command(char *input);

/**
 * Display the parsed command (for debugging)
 * 
 * @param cmd: The Command structure to display
 */
void display_command(Command cmd);

/**
 * Free allocated memory in Command structure
 * 
 * @param cmd: The Command structure to free
 */
void free_command(Command cmd);

#endif
