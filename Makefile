# Makefile for CAST Log Analyzer (Windows MinGW)

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/castlog_analyzer.exe

# Source and object files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BIN_DIR)

# Link object files to create executable
$(TARGET): $(OBJECTS)
	@echo Linking $@...
	@$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo Build complete: $@

# Compile source files to object files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@echo Compiling $<...
	@$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo Cleaning build artifacts...
	@rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo Clean complete

# Rebuild everything
rebuild: clean all

# Run the program (example)
run: $(TARGET)
	@$(TARGET) -h

# Install (copy to system directory - optional)
install: $(TARGET)
	@echo Installing $(TARGET)...
	@copy $(TARGET) C:\Windows\System32\
	@echo Installation complete

# Show help
help:
	@echo Available targets:
	@echo   all      - Build the project (default)
	@echo   clean    - Remove build artifacts
	@echo   rebuild  - Clean and build
	@echo   run      - Run the program with -h
	@echo   install  - Install to system directory
	@echo   help     - Show this help message

# Phony targets
.PHONY: all clean rebuild run install help directories
