#ifndef FILTER_H
#define FILTER_H

#include "log_parser.h"

/* Filter configuration */
typedef struct {
    LogLevel min_level;          /* Minimum log level to include */
    char keyword[256];           /* Keyword to search for */
    char start_time[MAX_TIMESTAMP_LENGTH];  /* Start time filter */
    char end_time[MAX_TIMESTAMP_LENGTH];    /* End time filter */
    int use_level_filter;        /* Enable level filtering */
    int use_keyword_filter;      /* Enable keyword filtering */
    int use_time_filter;         /* Enable time filtering */
} FilterConfig;

/* Initialize filter configuration */
void init_filter(FilterConfig* filter);

/* Check if a log entry matches the filter criteria */
int matches_filter(const LogEntry* entry, const FilterConfig* filter);

/* Filter log file and process matching entries */
int process_log_file_with_filter(const char* filename,
                                   AnalysisStats* stats,
                                   const FilterConfig* filter);

#endif /* FILTER_H */
