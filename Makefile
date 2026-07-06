# Mini Linux Shell with Process Scheduler - Makefile
# This Makefile compiles the shell project with all modules

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
LDFLAGS = -lm

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
OBJ_DIR = build/obj

# Source files
SOURCES = $(SRC_DIR)/main.c \
          $(SRC_DIR)/command_parser.c \
          $(SRC_DIR)/process_manager.c \
          $(SRC_DIR)/scheduler.c \
          $(SRC_DIR)/execution_engine.c \
          $(SRC_DIR)/background_handler.c

# Object files
OBJECTS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))

# Target executable
TARGET = $(BUILD_DIR)/minishell

# Default target
all: $(TARGET)

# Create build directories
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Build the executable
$(TARGET): $(OBJ_DIR) $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $(OBJECTS) $(LDFLAGS)
	@echo "✓ Build successful: $(TARGET)"

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -I$(INC_DIR) -c $< -o $@
	@echo "✓ Compiled: $<"

# Run the shell
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	@rm -rf $(BUILD_DIR)
	@echo "✓ Build artifacts removed"

# Help target
help:
	@echo "Mini Linux Shell Makefile"
	@echo "========================="
	@echo "Targets:"
	@echo "  all    - Build the project (default)"
	@echo "  run    - Build and run the shell"
	@echo "  clean  - Remove build artifacts"
	@echo "  help   - Show this help message"

# Phony targets
.PHONY: all run clean help
