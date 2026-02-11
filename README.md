# CAST Log Analyzer

![Version](https://img.shields.io/badge/version-3.0-blue)
![Language](https://img.shields.io/badge/language-C-brightgreen)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)

A powerful C-based log analysis tool designed to parse and analyze CAST analysis tool log files, extracting key information and generating comprehensive reports.

## Features

### Core Functionality
- Parse CAST analysis log files (single or directory)
- Extract version information (CAST-MS, CAIP versions)
- Identify analyzers used (SQL, .NET, HTML5/JavaScript, etc.)
- Calculate analysis duration with millisecond precision
- List all extensions/plugins used
- Count errors, warnings, and info messages
- Generate comprehensive summary reports

### Filtering (v2.0)
- Filter by log level (ERROR, WARNING, INFO)
- Search by keyword (case-insensitive)
- Filter by time range (start/end timestamps)
- Combine multiple filters

### Export Capabilities (v3.0)
- Export statistics to CSV
- Export statistics to JSON
- Export filtered log entries to CSV
- Multiple export formats in single run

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

### Basic Analysis
```bash
# Analyze a single log file
./bin/castlog_analyzer.exe -f path/to/logfile.log

# Analyze an entire directory
./bin/castlog_analyzer.exe -d path/to/logs/

# Save report to file
./bin/castlog_analyzer.exe -f logfile.log -o report.txt
```

### Filtering
```bash
# Filter by log level
./bin/castlog_analyzer.exe -f logfile.log -l ERROR

# Search by keyword
./bin/castlog_analyzer.exe -f logfile.log -k "SQL Analyzer"

# Filter by time range
./bin/castlog_analyzer.exe -f logfile.log -s "2026-01-30 09:00:00.000" -e "2026-01-30 12:00:00.000"

# Combine filters
./bin/castlog_analyzer.exe -f logfile.log -l WARNING -k "error"
```

### Export
```bash
# Export statistics to CSV
./bin/castlog_analyzer.exe -f logfile.log --csv stats.csv

# Export statistics to JSON
./bin/castlog_analyzer.exe -f logfile.log --json stats.json

# Export log entries to CSV
./bin/castlog_analyzer.exe -f logfile.log --export-logs entries.csv

# Export with filtering
./bin/castlog_analyzer.exe -f logfile.log -k "SQL" --export-logs sql_entries.csv

# Multiple exports
./bin/castlog_analyzer.exe -f logfile.log -o report.txt --csv stats.csv --json stats.json
```

For detailed usage information, see [docs/USER_GUIDE.md](docs/USER_GUIDE.md)

## Output

The analyzer generates reports containing:
- CAST product version and build number
- List of analyzers executed
- Total analysis time
- Extensions/plugins used
- Error and warning counts
- Timeline of major events

## Quick Start

1. Clone the repository
```bash
git clone https://github.com/kwang1466/IntegrationExp.git
cd IntegrationExp
```

2. Build the project
```bash
make
```

3. Try the example
```bash
./bin/castlog_analyzer.exe -f examples/sqlanalyzer.log
```

## Documentation

- **[Build Guide](docs/BUILD_GUIDE.md)** - Building and compilation instructions ⭐ NEW
- **[User Guide](docs/USER_GUIDE.md)** - Comprehensive usage guide with examples
- **[Project Summary](docs/PROJECT_SUMMARY.md)** - Development timeline and technical details
- **[Code Traceability](docs/CODE_JIRA_TRACEABILITY.md)** - Code to Jira mapping ⭐ NEW
- **[Status Summary](docs/JIRA_STATUS_SUMMARY.md)** - Project status and progress ⭐ NEW

## Development

This project follows the Scrum methodology with tasks tracked in Jira.

### Jira Project
- **Project**: KJRB
- **URL**: https://testcasthighlight.atlassian.net/jira/software/projects/KJRB

### Epics (Completed)
- ✅ KJRB-1: Project Infrastructure Setup (v1.0)
- ✅ KJRB-2: Core Log Parsing Engine (v1.0)
- ✅ KJRB-3: Filter and Search Capabilities (v2.0)
- ✅ KJRB-4: Statistics and Reporting (v3.0)
- 📋 KJRB-5: Performance Optimization (Planned)

### Version History
- **v3.0** (Current) - Export capabilities (CSV, JSON)
- **v2.0** - Filtering features (level, keyword, time range)
- **v1.0** - Core parsing and analysis

## Examples

The `examples/` directory contains real CAST log files:
- `sample.log` - Basic analysis log (188 lines)
- `runanalysis.log` - Full analysis run (1,308 lines)
- `sqlanalyzer.log` - SQL analyzer execution (940 lines)
- Various export examples (.csv, .json, .txt)

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Submit a pull request

## License

MIT License

## Author

kwang1466
- GitHub: https://github.com/kwang1466
- Jira: k.wang@castsoftware.com

## Acknowledgments

Co-Authored-By: Claude Sonnet 4.5 <noreply@anthropic.com>
