#include "log_parser.h"
#include <ctype.h>

/* Parse a single log line */
int parse_log_line(const char* line, LogEntry* entry) {
    if (!line || !entry) {
        return -1;
    }

    /* CAST log format: "2026-01-30 09:20:33.000 [INFO] message" */
    char level_str[MAX_LEVEL_LENGTH] = {0};

    /* Extract timestamp (first 23 characters) */
    if (strlen(line) < 30) {
        return -1;
    }

    strncpy(entry->timestamp, line, 23);
    entry->timestamp[23] = '\0';

    /* Find log level between brackets */
    const char* level_start = strchr(line, '[');
    const char* level_end = strchr(line, ']');

    if (level_start && level_end && level_end > level_start) {
        int level_len = level_end - level_start - 1;
        if (level_len > 0 && level_len < MAX_LEVEL_LENGTH) {
            strncpy(level_str, level_start + 1, level_len);
            level_str[level_len] = '\0';
            entry->level = get_log_level(level_str);
        }
    } else {
        entry->level = LOG_LEVEL_UNKNOWN;
    }

    /* Extract message (after ']') */
    if (level_end) {
        const char* msg_start = level_end + 1;
        /* Skip whitespace */
        while (*msg_start && isspace(*msg_start)) {
            msg_start++;
        }
        strncpy(entry->message, msg_start, MAX_MESSAGE_LENGTH - 1);
        entry->message[MAX_MESSAGE_LENGTH - 1] = '\0';

        /* Remove trailing newline */
        size_t msg_len = strlen(entry->message);
        if (msg_len > 0 && entry->message[msg_len - 1] == '\n') {
            entry->message[msg_len - 1] = '\0';
        }
    }

    return 0;
}

/* Get log level from string */
LogLevel get_log_level(const char* level_str) {
    if (!level_str) return LOG_LEVEL_UNKNOWN;

    if (strcmp(level_str, "INFO") == 0) return LOG_LEVEL_INFO;
    if (strcmp(level_str, "WARNING") == 0) return LOG_LEVEL_WARNING;
    if (strcmp(level_str, "ERROR") == 0) return LOG_LEVEL_ERROR;
    if (strcmp(level_str, "DEBUG") == 0) return LOG_LEVEL_DEBUG;

    return LOG_LEVEL_UNKNOWN;
}

/* Get log level name as string */
const char* log_level_to_string(LogLevel level) {
    switch (level) {
        case LOG_LEVEL_INFO: return "INFO";
        case LOG_LEVEL_WARNING: return "WARNING";
        case LOG_LEVEL_ERROR: return "ERROR";
        case LOG_LEVEL_DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}

/* Initialize statistics structure */
void init_stats(AnalysisStats* stats) {
    if (!stats) return;

    memset(stats, 0, sizeof(AnalysisStats));
    stats->total_lines = 0;
    stats->info_count = 0;
    stats->warning_count = 0;
    stats->error_count = 0;
    stats->analyzer_count = 0;
    stats->extension_count = 0;
}

/* Extract CAST version information */
int extract_version_info(const LogEntry* entry, CastVersion* version) {
    if (!entry || !version) return -1;

    /* Look for "Version:" or "CAIP Version:" patterns */
    if (strstr(entry->message, "Version:")) {
        /* Example: "Product: CAST-MS" and "Version: 8.3.60.1" */
        if (strstr(entry->message, "Product:")) {
            sscanf(entry->message, "Product: %63s", version->product_name);
        }

        const char* ver_pos = strstr(entry->message, "Version: ");
        if (ver_pos) {
            sscanf(ver_pos + 9, "%63s", version->version);
            return 0;
        }
    }

    /* CAIP Version: CAST 8.3.60 ( Build 11512 ) */
    if (strstr(entry->message, "CAIP Version:")) {
        const char* caip = strstr(entry->message, "CAIP Version:");
        if (caip) {
            strcpy(version->product_name, "CAIP");
            sscanf(caip, "CAIP Version: CAST %63s ( Build %63s )",
                   version->version, version->build);
            /* Remove trailing ')' from build */
            char* paren = strchr(version->build, ')');
            if (paren) *paren = '\0';
            return 0;
        }
    }

    return -1;
}

/* Extract analyzer information */
int extract_analyzer_info(const LogEntry* entry, AnalyzerInfo* analyzer) {
    if (!entry || !analyzer) return -1;

    /* Look for analyzer patterns */
    /* Example: "run-sql-analyzer", "run-net-analyzer", "run-html5javascript-analyzer" */
    if (strstr(entry->message, "analyzer") || strstr(entry->message, "Analyzer")) {
        if (strstr(entry->message, "sql") || strstr(entry->message, "SQL")) {
            strcpy(analyzer->name, "SQL Analyzer");
        } else if (strstr(entry->message, "net") || strstr(entry->message, ".NET")) {
            strcpy(analyzer->name, ".NET Analyzer");
        } else if (strstr(entry->message, "html5") || strstr(entry->message, "HTML5")) {
            strcpy(analyzer->name, "HTML5/JavaScript Analyzer");
        }
    }

    /* Look for "Registering extension com.castsoftware.sqlanalyzer" */
    if (strstr(entry->message, "Registering extension com.castsoftware.sqlanalyzer")) {
        const char* ver = strstr(entry->message, "sqlanalyzer ");
        if (ver) {
            strcpy(analyzer->name, "SQL Analyzer");
            sscanf(ver + 12, "%63s", analyzer->version);
            /* Remove trailing dot */
            size_t len = strlen(analyzer->version);
            if (len > 0 && analyzer->version[len-1] == '.') {
                analyzer->version[len-1] = '\0';
            }
            return 0;
        }
    }

    return -1;
}

/* Extract extension information */
int extract_extension_info(const LogEntry* entry, char* extension) {
    if (!entry || !extension) return -1;

    /* Look for "extension is already downloaded" or "Registering extension" */
    if (strstr(entry->message, "extension is already downloaded")) {
        /* Extract 'com.castsoftware.xxx.version' */
        const char* quote1 = strchr(entry->message, '\'');
        const char* quote2 = quote1 ? strchr(quote1 + 1, '\'') : NULL;

        if (quote1 && quote2) {
            int len = quote2 - quote1 - 1;
            if (len > 0 && len < MAX_EXTENSION_NAME) {
                strncpy(extension, quote1 + 1, len);
                extension[len] = '\0';
                return 0;
            }
        }
    }

    if (strstr(entry->message, "Registering extension")) {
        /* Format: "Registering extension com.castsoftware.xxx version." */
        const char* ext_start = strstr(entry->message, "com.castsoftware.");
        if (ext_start) {
            sscanf(ext_start, "%255s", extension);
            /* Remove trailing dot */
            size_t len = strlen(extension);
            if (len > 0 && extension[len-1] == '.') {
                extension[len-1] = '\0';
            }
            return 0;
        }
    }

    return -1;
}

/* Process a log file */
int process_log_file(const char* filename, AnalysisStats* stats) {
    if (!filename || !stats) {
        return -1;
    }

    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file %s\n", filename);
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    LogEntry entry;
    int first_line = 1;

    while (fgets(line, sizeof(line), file)) {
        stats->total_lines++;

        if (parse_log_line(line, &entry) == 0) {
            /* Save first timestamp */
            if (first_line) {
                strcpy(stats->start_time, entry.timestamp);
                first_line = 0;
            }
            /* Update last timestamp */
            strcpy(stats->end_time, entry.timestamp);

            /* Count by level */
            switch (entry.level) {
                case LOG_LEVEL_INFO:
                    stats->info_count++;
                    break;
                case LOG_LEVEL_WARNING:
                    stats->warning_count++;
                    break;
                case LOG_LEVEL_ERROR:
                    stats->error_count++;
                    break;
                default:
                    break;
            }

            /* Extract version info */
            CastVersion version;
            if (extract_version_info(&entry, &version) == 0) {
                if (strlen(version.product_name) > 0) {
                    stats->cast_version = version;
                }
            }

            /* Extract analyzer info */
            AnalyzerInfo analyzer;
            memset(&analyzer, 0, sizeof(analyzer));
            if (extract_analyzer_info(&entry, &analyzer) == 0) {
                if (strlen(analyzer.name) > 0) {
                    /* Check if analyzer already exists */
                    int found = 0;
                    for (int i = 0; i < stats->analyzer_count; i++) {
                        if (strcmp(stats->analyzers[i].name, analyzer.name) == 0) {
                            found = 1;
                            stats->analyzers[i].execution_count++;
                            if (strlen(analyzer.version) > 0) {
                                strcpy(stats->analyzers[i].version, analyzer.version);
                            }
                            break;
                        }
                    }
                    if (!found && stats->analyzer_count < 32) {
                        analyzer.execution_count = 1;
                        stats->analyzers[stats->analyzer_count++] = analyzer;
                    }
                }
            }

            /* Extract extension info */
            char extension[MAX_EXTENSION_NAME];
            if (extract_extension_info(&entry, extension) == 0) {
                if (strlen(extension) > 0) {
                    /* Check if extension already exists */
                    int found = 0;
                    for (int i = 0; i < stats->extension_count; i++) {
                        if (strcmp(stats->extensions[i], extension) == 0) {
                            found = 1;
                            break;
                        }
                    }
                    if (!found && stats->extension_count < 256) {
                        strcpy(stats->extensions[stats->extension_count++], extension);
                    }
                }
            }
        }
    }

    fclose(file);
    return 0;
}

/* Calculate duration between timestamps */
double calculate_duration(const char* start, const char* end) {
    /* Simplified: just parse and subtract */
    /* Format: "2026-01-30 09:20:33.000" */
    struct tm start_tm = {0}, end_tm = {0};
    int start_ms = 0, end_ms = 0;

    sscanf(start, "%d-%d-%d %d:%d:%d.%d",
           &start_tm.tm_year, &start_tm.tm_mon, &start_tm.tm_mday,
           &start_tm.tm_hour, &start_tm.tm_min, &start_tm.tm_sec, &start_ms);

    sscanf(end, "%d-%d-%d %d:%d:%d.%d",
           &end_tm.tm_year, &end_tm.tm_mon, &end_tm.tm_mday,
           &end_tm.tm_hour, &end_tm.tm_min, &end_tm.tm_sec, &end_ms);

    start_tm.tm_year -= 1900;
    start_tm.tm_mon -= 1;
    end_tm.tm_year -= 1900;
    end_tm.tm_mon -= 1;

    time_t start_time = mktime(&start_tm);
    time_t end_time = mktime(&end_tm);

    return difftime(end_time, start_time) + (end_ms - start_ms) / 1000.0;
}

/* Print analysis report */
void print_report(const AnalysisStats* stats, FILE* output) {
    if (!stats || !output) return;

    fprintf(output, "\n");
    fprintf(output, "========================================\n");
    fprintf(output, "  CAST Log Analysis Report\n");
    fprintf(output, "========================================\n\n");

    /* Version information */
    if (strlen(stats->cast_version.product_name) > 0) {
        fprintf(output, "CAST Version Information:\n");
        fprintf(output, "  Product: %s\n", stats->cast_version.product_name);
        fprintf(output, "  Version: %s\n", stats->cast_version.version);
        if (strlen(stats->cast_version.build) > 0) {
            fprintf(output, "  Build:   %s\n", stats->cast_version.build);
        }
        fprintf(output, "\n");
    }

    /* Time information */
    fprintf(output, "Analysis Timeline:\n");
    fprintf(output, "  Start Time: %s\n", stats->start_time);
    fprintf(output, "  End Time:   %s\n", stats->end_time);
    double duration = calculate_duration(stats->start_time, stats->end_time);
    fprintf(output, "  Duration:   %.2f seconds (%.2f minutes)\n",
            duration, duration / 60.0);
    fprintf(output, "\n");

    /* Analyzers used */
    if (stats->analyzer_count > 0) {
        fprintf(output, "Analyzers Used (%d):\n", stats->analyzer_count);
        for (int i = 0; i < stats->analyzer_count; i++) {
            fprintf(output, "  - %s", stats->analyzers[i].name);
            if (strlen(stats->analyzers[i].version) > 0) {
                fprintf(output, " (version %s)", stats->analyzers[i].version);
            }
            fprintf(output, " - Executed %d time(s)\n",
                    stats->analyzers[i].execution_count);
        }
        fprintf(output, "\n");
    }

    /* Extensions */
    if (stats->extension_count > 0) {
        fprintf(output, "Extensions/Plugins (%d):\n", stats->extension_count);
        for (int i = 0; i < stats->extension_count && i < 20; i++) {
            fprintf(output, "  - %s\n", stats->extensions[i]);
        }
        if (stats->extension_count > 20) {
            fprintf(output, "  ... and %d more extensions\n",
                    stats->extension_count - 20);
        }
        fprintf(output, "\n");
    }

    /* Statistics */
    fprintf(output, "Log Statistics:\n");
    fprintf(output, "  Total Lines: %d\n", stats->total_lines);
    fprintf(output, "  INFO:        %d\n", stats->info_count);
    fprintf(output, "  WARNING:     %d\n", stats->warning_count);
    fprintf(output, "  ERROR:       %d\n", stats->error_count);
    fprintf(output, "\n");

    fprintf(output, "========================================\n\n");
}

/* Cleanup */
void cleanup_stats(AnalysisStats* stats) {
    /* Nothing to free in current implementation */
    /* This is for future memory allocations */
}
