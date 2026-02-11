#include "filter.h"
#include <string.h>
#include <ctype.h>

/* Initialize filter configuration */
void init_filter(FilterConfig* filter) {
    if (!filter) return;

    memset(filter, 0, sizeof(FilterConfig));
    filter->min_level = LOG_LEVEL_UNKNOWN;
    filter->use_level_filter = 0;
    filter->use_keyword_filter = 0;
    filter->use_time_filter = 0;
}

/* Compare timestamps (simplified comparison) */
static int compare_timestamps(const char* ts1, const char* ts2) {
    /* Simple string comparison works for ISO format timestamps */
    return strcmp(ts1, ts2);
}

/* Case-insensitive substring search */
static int contains_keyword(const char* text, const char* keyword) {
    if (!text || !keyword) return 0;
    if (strlen(keyword) == 0) return 1;

    size_t text_len = strlen(text);
    size_t keyword_len = strlen(keyword);

    if (keyword_len > text_len) return 0;

    for (size_t i = 0; i <= text_len - keyword_len; i++) {
        int match = 1;
        for (size_t j = 0; j < keyword_len; j++) {
            if (tolower((unsigned char)text[i + j]) !=
                tolower((unsigned char)keyword[j])) {
                match = 0;
                break;
            }
        }
        if (match) return 1;
    }

    return 0;
}

/* Check if entry matches filter criteria */
int matches_filter(const LogEntry* entry, const FilterConfig* filter) {
    if (!entry || !filter) return 0;

    /* Check log level filter */
    if (filter->use_level_filter) {
        if (entry->level == LOG_LEVEL_UNKNOWN) return 0;
        if (filter->min_level == LOG_LEVEL_ERROR && entry->level != LOG_LEVEL_ERROR) {
            return 0;
        }
        if (filter->min_level == LOG_LEVEL_WARNING &&
            entry->level != LOG_LEVEL_WARNING &&
            entry->level != LOG_LEVEL_ERROR) {
            return 0;
        }
        /* INFO and DEBUG include all levels */
    }

    /* Check time filter */
    if (filter->use_time_filter) {
        if (strlen(filter->start_time) > 0) {
            if (compare_timestamps(entry->timestamp, filter->start_time) < 0) {
                return 0;
            }
        }
        if (strlen(filter->end_time) > 0) {
            if (compare_timestamps(entry->timestamp, filter->end_time) > 0) {
                return 0;
            }
        }
    }

    /* Check keyword filter */
    if (filter->use_keyword_filter) {
        if (!contains_keyword(entry->message, filter->keyword)) {
            return 0;
        }
    }

    return 1;
}

/* Process log file with filter */
int process_log_file_with_filter(const char* filename,
                                   AnalysisStats* stats,
                                   const FilterConfig* filter) {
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
    int filtered_count = 0;

    while (fgets(line, sizeof(line), file)) {
        stats->total_lines++;

        if (parse_log_line(line, &entry) == 0) {
            /* Apply filter */
            if (filter && !matches_filter(&entry, filter)) {
                continue;  /* Skip this entry */
            }

            filtered_count++;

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

    if (filter && (filter->use_level_filter ||
                   filter->use_keyword_filter ||
                   filter->use_time_filter)) {
        printf("  Filtered: %d entries matched (out of %d total)\n",
               filtered_count, stats->total_lines);
    }

    return 0;
}
