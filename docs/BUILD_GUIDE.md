# Build Guide

## Prerequisites

### Windows
- **MinGW-w64** or **MSYS2** (provides gcc and Unix tools)
- **Git Bash** (also provides Unix tools)
- **Make** utility

### Linux
- **GCC** compiler
- **Make** utility

## Quick Start

### Building the Project

```bash
# Build the project
make

# Or explicitly
make all
```

### Cleaning Build Artifacts

```bash
# Clean build files
make clean
```

### Rebuild from Scratch

```bash
# Clean and rebuild
make rebuild
```

## Makefile Targets

| Target | Description | Example |
|--------|-------------|---------|
| `all` | Build the project (default) | `make` or `make all` |
| `clean` | Remove build artifacts | `make clean` |
| `rebuild` | Clean and rebuild | `make rebuild` |
| `run` | Run the program with -h | `make run` |
| `install` | Install to system directory | `make install` |
| `info` | Show system information | `make info` |
| `help` | Show available targets | `make help` |

## System Information

To check your build environment:

```bash
make info
```

Output example:
```
System Information:
  OS: Windows
  CC: gcc
  Target: bin/castlog_analyzer.exe
  Build Dir: build
  Bin Dir: bin
```

## Common Issues and Solutions

### Issue 1: "rm: command not found"

**Problem**: Windows command prompt doesn't have Unix commands

**Solution**: Use one of these environments:
- MinGW/MSYS2
- Git Bash
- WSL (Windows Subsystem for Linux)

**Don't use**: Windows CMD or PowerShell directly

### Issue 2: "gcc: command not found"

**Problem**: GCC compiler not installed or not in PATH

**Solution**:
1. Install MinGW-w64 or MSYS2
2. Add GCC to your PATH:
   ```bash
   # Example path for MinGW
   export PATH="/c/MinGW/bin:$PATH"
   ```

### Issue 3: "make: command not found"

**Problem**: Make utility not installed

**Solution**:
- **Windows**: Install MinGW-w64 or MSYS2 (includes make)
- **Linux**: `sudo apt-get install build-essential`

### Issue 4: Build fails with permission errors

**Problem**: No write permissions to build directories

**Solution**:
```bash
# Clean with sudo if needed
sudo make clean

# Or change directory permissions
chmod -R u+w build bin
```

## Environment Setup

### Windows - MinGW/MSYS2

1. Download and install MSYS2 from https://www.msys2.org/

2. Open MSYS2 terminal and install tools:
   ```bash
   pacman -S mingw-w64-x86_64-gcc
   pacman -S make
   ```

3. Add to Windows PATH:
   ```
   C:\msys64\mingw64\bin
   C:\msys64\usr\bin
   ```

### Windows - Git Bash

1. Download and install Git for Windows (includes Git Bash)

2. Open Git Bash terminal

3. Navigate to project directory and run `make`

### Linux (Ubuntu/Debian)

```bash
sudo apt-get update
sudo apt-get install build-essential
```

### Linux (Fedora/RHEL)

```bash
sudo dnf install gcc make
```

### macOS

```bash
xcode-select --install
```

## Build Process Details

### 1. Compilation

The Makefile compiles each `.c` file in `src/` to an object file (`.o`) in `build/`:

```
src/log_parser.c  → build/log_parser.o
src/filter.c      → build/filter.o
src/export.c      → build/export.o
src/main.c        → build/main.o
```

### 2. Linking

All object files are linked together to create the executable:

```
build/*.o → bin/castlog_analyzer.exe (Windows)
build/*.o → bin/castlog_analyzer (Linux)
```

### 3. Optimization

Compiler flags used:
- `-Wall` - Enable all warnings
- `-Wextra` - Enable extra warnings
- `-O2` - Optimization level 2
- `-Iinclude` - Include directory for headers

## Directory Structure After Build

```
IntegrationExp/
├── bin/
│   └── castlog_analyzer.exe    # Executable (Windows)
├── build/
│   ├── log_parser.o             # Object files
│   ├── filter.o
│   ├── export.o
│   └── main.o
├── src/                         # Source files
├── include/                     # Header files
└── Makefile                     # Build configuration
```

## Troubleshooting Build Warnings

### Warning: "unused parameter 'stats'"

```
src/log_parser.c:391:35: warning: unused parameter 'stats' [-Wunused-parameter]
```

**Status**: Known warning, safe to ignore
**Reason**: Parameter reserved for future use (memory cleanup)
**Impact**: None - does not affect functionality

## Advanced Usage

### Custom Compiler

```bash
make CC=clang
```

### Debug Build

```bash
make CFLAGS="-Wall -Wextra -g -Iinclude"
```

### Verbose Build

```bash
make V=1
```

### Parallel Build

```bash
make -j4  # Use 4 parallel jobs
```

## CI/CD Integration

### GitHub Actions Example

```yaml
name: Build

on: [push, pull_request]

jobs:
  build:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v2
      - uses: msys2/setup-msys2@v2
        with:
          msystem: MINGW64
          install: mingw-w64-x86_64-gcc make
      - name: Build
        shell: msys2 {0}
        run: |
          make
          make test
```

## Installation

### User Installation

```bash
# Build the project
make

# Install to user directory (no sudo needed)
mkdir -p ~/bin
cp bin/castlog_analyzer.exe ~/bin/
export PATH="$HOME/bin:$PATH"
```

### System-wide Installation

```bash
# Build and install (requires admin/sudo)
make install
```

## Uninstallation

### Windows (MinGW)

```bash
rm /c/Windows/System32/castlog_analyzer.exe
```

### Linux

```bash
sudo rm /usr/local/bin/castlog_analyzer
```

## Related Documentation

- [README.md](../README.md) - Project overview
- [USER_GUIDE.md](USER_GUIDE.md) - Usage guide
- [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) - Development details

---

**Last Updated**: 2026-02-11
**Jira Issue**: KJRB-7
