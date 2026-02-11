#ifndef EXPORT_H
#define EXPORT_H

#include "log_parser.h"
#include "filter.h"

/* Export format */
typedef enum {
    EXPORT_FORMAT_TEXT,
    EXPORT_FORMAT_CSV,
    EXPORT_FORMAT_JSON
} ExportFormat;

/* Export configuration */
typedef struct {
    ExportFormat format;
    const char* output_file;
    int include_header;
} ExportConfig;

/* Export statistics to CSV */
int export_stats_to_csv(const AnalysisStats* stats, const char* filename);

/* Export individual log entries to CSV */
int export_log_entries_to_csv(const char* input_file,
                                const char* output_file,
                                const FilterConfig* filter);

/* Export statistics to JSON */
int export_stats_to_json(const AnalysisStats* stats, const char* filename);

#endif /* EXPORT_H */
