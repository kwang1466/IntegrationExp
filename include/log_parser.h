#ifndef LOG_PARSER_H
#define LOG_PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Maximum buffer sizes */
#define MAX_LINE_LENGTH 4096
#define MAX_TIMESTAMP_LENGTH 32
#define MAX_LEVEL_LENGTH 16
#define MAX_MESSAGE_LENGTH 4000
#define MAX_VERSION_LENGTH 64
#define MAX_ANALYZER_NAME 128
#define MAX_EXTENSION_NAME 256

/* Log levels */
typedef enum {
    LOG_LEVEL_UNKNOWN = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_DEBUG
} LogLevel;

/* Log entry structure */
typedef struct {
    char timestamp[MAX_TIMESTAMP_LENGTH];
    LogLevel level;
    char message[MAX_MESSAGE_LENGTH];
} LogEntry;

/* CAST version information */
typedef struct {
    char product_name[MAX_VERSION_LENGTH];
    char version[MAX_VERSION_LENGTH];
    char build[MAX_VERSION_LENGTH];
} CastVersion;

/* Analyzer information */
typedef struct {
    char name[MAX_ANALYZER_NAME];
    char version[MAX_VERSION_LENGTH];
    int execution_count;
} AnalyzerInfo;

/* Analysis statistics */
typedef struct {
    int total_lines;
    int info_count;
    int warning_count;
    int error_count;
    char start_time[MAX_TIMESTAMP_LENGTH];
    char end_time[MAX_TIMESTAMP_LENGTH];
    CastVersion cast_version;
    AnalyzerInfo analyzers[32];
    int analyzer_count;
    char extensions[256][MAX_EXTENSION_NAME];
    int extension_count;
} AnalysisStats;

/* Function prototypes */

/* Parse a single log line into LogEntry structure */
int parse_log_line(const char* line, LogEntry* entry);

/* Extract log level from string */
LogLevel get_log_level(const char* level_str);

/* Get log level name as string */
const char* log_level_to_string(LogLevel level);

/* Initialize statistics structure */
void init_stats(AnalysisStats* stats);

/* Process a log file and collect statistics */
int process_log_file(const char* filename, AnalysisStats* stats);

/* Extract CAST version information from log entry */
int extract_version_info(const LogEntry* entry, CastVersion* version);

/* Extract analyzer information */
int extract_analyzer_info(const LogEntry* entry, AnalyzerInfo* analyzer);

/* Extract extension information */
int extract_extension_info(const LogEntry* entry, char* extension);

/* Calculate duration between two timestamps */
double calculate_duration(const char* start, const char* end);

/* Print analysis report */
void print_report(const AnalysisStats* stats, FILE* output);

/* Free resources */
void cleanup_stats(AnalysisStats* stats);

#endif /* LOG_PARSER_H */
