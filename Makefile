# Makefile for CAST Log Analyzer (Cross-platform: Windows MinGW/Linux)
# Note: On Windows, use MinGW/MSYS environment with standard Unix commands

# Detect operating system for informational purposes
ifeq ($(OS),Windows_NT)
    DETECTED_OS := Windows
    TARGET_EXT := .exe
else
    DETECTED_OS := $(shell uname -s)
    TARGET_EXT :=
endif

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
LDFLAGS =

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Use Unix-style commands (available in MinGW/MSYS on Windows)
RM = rm -rf
MKDIR = mkdir -p
COPY = cp

# Target executable
TARGET = $(BIN_DIR)/castlog_analyzer$(TARGET_EXT)

# Source and object files
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c,$(BUILD_DIR)/%.o,$(SOURCES))

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@$(MKDIR) $(BUILD_DIR)
	@$(MKDIR) $(BIN_DIR)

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
	@$(RM) $(BUILD_DIR) $(BIN_DIR)
	@echo Clean complete

# Rebuild everything
rebuild: clean all

# Run the program (example)
run: $(TARGET)
	@$(TARGET) -h

# Install (copy to system directory - optional)
install: $(TARGET)
	@echo Installing $(TARGET)...
ifeq ($(DETECTED_OS),Windows)
	@$(COPY) $(TARGET) /c/Windows/System32/
else
	@sudo $(COPY) $(TARGET) /usr/local/bin/
endif
	@echo Installation complete

# Show system info
info:
	@echo System Information:
	@echo   OS: $(DETECTED_OS)
	@echo   CC: $(CC)
	@echo   Target: $(TARGET)
	@echo   Build Dir: $(BUILD_DIR)
	@echo   Bin Dir: $(BIN_DIR)

# Show help
help:
	@echo Available targets:
	@echo   all      - Build the project (default)
	@echo   clean    - Remove build artifacts
	@echo   rebuild  - Clean and build
	@echo   run      - Run the program with -h
	@echo   install  - Install to system directory
	@echo   info     - Show system information
	@echo   help     - Show this help message

# Phony targets
.PHONY: all clean rebuild run install info help directories
