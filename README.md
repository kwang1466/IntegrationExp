# CAST Log Analyzer

A C-based log analysis tool designed to parse and analyze CAST analysis tool log files, extracting key information and generating comprehensive reports.

## Features

- Parse CAST analysis log files
- Extract version information (CAST-MS, CAIP versions)
- Identify analyzers used (SQL, .NET, HTML5/JavaScript, etc.)
- Calculate analysis duration
- List all extensions/plugins used
- Count errors and warnings
- Generate summary reports

## Project Structure

```
IntegrationExp/
├── src/              # Source files (.c)
├── include/          # Header files (.h)
├── tests/            # Test files
├── docs/             # Documentation
├── examples/         # Example log files
├── logs/             # Output logs
├── Makefile          # Build configuration
└── README.md         # This file
```

## Building on Windows

### Prerequisites

- MinGW-w64 (GCC compiler for Windows)
- Make utility

### Build Instructions

```bash
# Build the project
make

# Clean build artifacts
make clean

# Run tests
make test

# Install (optional)
make install
```

## Usage

```bash
# Analyze a single log file
./castlog_analyzer -f path/to/logfile.log

# Analyze an entire directory
./castlog_analyzer -d path/to/logs/

# Generate detailed report
./castlog_analyzer -f logfile.log -o report.txt

# Filter by log level
./castlog_analyzer -f logfile.log -l ERROR
```

## Output

The analyzer generates reports containing:
- CAST product version and build number
- List of analyzers executed
- Total analysis time
- Extensions/plugins used
- Error and warning counts
- Timeline of major events

## Development

This project follows the Scrum methodology with tasks tracked in Jira (project KJRB).

### Current Epics
- KJRB-1: Project Infrastructure Setup
- KJRB-2: Core Log Parsing Engine
- KJRB-3: Filter and Search Capabilities
- KJRB-4: Statistics and Reporting
- KJRB-5: Performance Optimization

## License

MIT License

## Author

Integration Experiment Project
