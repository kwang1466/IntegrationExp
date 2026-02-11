#include "export.h"
#include <string.h>

/* Escape CSV field if it contains special characters */
static void write_csv_field(FILE* f, const char* field) {
    if (!field) {
        fprintf(f, "\"\"");
        return;
    }

    /* Check if field needs quoting */
    int needs_quote = 0;
    if (strchr(field, ',') || strchr(field, '"') || strchr(field, '\n')) {
        needs_quote = 1;
    }

    if (needs_quote) {
        fprintf(f, "\"");
        /* Escape quotes by doubling them */
        for (const char* p = field; *p; p++) {
            if (*p == '"') {
                fprintf(f, "\"\"");
            } else {
                fputc(*p, f);
            }
        }
        fprintf(f, "\"");
    } else {
        fprintf(f, "%s", field);
    }
}

/* Export statistics to CSV */
int export_stats_to_csv(const AnalysisStats* stats, const char* filename) {
    if (!stats || !filename) return -1;

    FILE* f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Error: Cannot create CSV file %s\n", filename);
        return -1;
    }

    /* Write summary section */
    fprintf(f, "CAST Log Analysis Summary\n");
    fprintf(f, "\n");

    fprintf(f, "Metric,Value\n");
    fprintf(f, "Total Log Lines,%d\n", stats->total_lines);
    fprintf(f, "INFO Count,%d\n", stats->info_count);
    fprintf(f, "WARNING Count,%d\n", stats->warning_count);
    fprintf(f, "ERROR Count,%d\n", stats->error_count);
    fprintf(f, "Start Time,%s\n", stats->start_time);
    fprintf(f, "End Time,%s\n", stats->end_time);

    double duration = calculate_duration(stats->start_time, stats->end_time);
    fprintf(f, "Duration (seconds),%.2f\n", duration);
    fprintf(f, "Duration (minutes),%.2f\n", duration / 60.0);

    if (strlen(stats->cast_version.product_name) > 0) {
        fprintf(f, "\n");
        fprintf(f, "CAST Product,%s\n", stats->cast_version.product_name);
        fprintf(f, "CAST Version,%s\n", stats->cast_version.version);
        if (strlen(stats->cast_version.build) > 0) {
            fprintf(f, "CAST Build,%s\n", stats->cast_version.build);
        }
    }

    /* Write analyzers section */
    if (stats->analyzer_count > 0) {
        fprintf(f, "\n");
        fprintf(f, "Analyzers\n");
        fprintf(f, "Name,Version,Execution Count\n");
        for (int i = 0; i < stats->analyzer_count; i++) {
            write_csv_field(f, stats->analyzers[i].name);
            fprintf(f, ",");
            write_csv_field(f, stats->analyzers[i].version);
            fprintf(f, ",%d\n", stats->analyzers[i].execution_count);
        }
    }

    /* Write extensions section */
    if (stats->extension_count > 0) {
        fprintf(f, "\n");
        fprintf(f, "Extensions/Plugins\n");
        fprintf(f, "Extension Name\n");
        for (int i = 0; i < stats->extension_count; i++) {
            write_csv_field(f, stats->extensions[i]);
            fprintf(f, "\n");
        }
    }

    fclose(f);
    printf("Statistics exported to CSV: %s\n", filename);
    return 0;
}

/* Export log entries to CSV */
int export_log_entries_to_csv(const char* input_file,
                                const char* output_file,
                                const FilterConfig* filter) {
    if (!input_file || !output_file) return -1;

    FILE* in = fopen(input_file, "r");
    if (!in) {
        fprintf(stderr, "Error: Cannot open input file %s\n", input_file);
        return -1;
    }

    FILE* out = fopen(output_file, "w");
    if (!out) {
        fprintf(stderr, "Error: Cannot create output file %s\n", output_file);
        fclose(in);
        return -1;
    }

    /* Write CSV header */
    fprintf(out, "Timestamp,Level,Message\n");

    char line[MAX_LINE_LENGTH];
    LogEntry entry;
    int count = 0;

    while (fgets(line, sizeof(line), in)) {
        if (parse_log_line(line, &entry) == 0) {
            /* Apply filter if provided */
            if (filter && !matches_filter(&entry, filter)) {
                continue;
            }

            /* Write CSV row */
            write_csv_field(out, entry.timestamp);
            fprintf(out, ",");
            write_csv_field(out, log_level_to_string(entry.level));
            fprintf(out, ",");
            write_csv_field(out, entry.message);
            fprintf(out, "\n");

            count++;
        }
    }

    fclose(in);
    fclose(out);

    printf("Exported %d log entries to CSV: %s\n", count, output_file);
    return 0;
}

/* Export statistics to JSON */
int export_stats_to_json(const AnalysisStats* stats, const char* filename) {
    if (!stats || !filename) return -1;

    FILE* f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Error: Cannot create JSON file %s\n", filename);
        return -1;
    }

    fprintf(f, "{\n");
    fprintf(f, "  \"summary\": {\n");
    fprintf(f, "    \"total_lines\": %d,\n", stats->total_lines);
    fprintf(f, "    \"info_count\": %d,\n", stats->info_count);
    fprintf(f, "    \"warning_count\": %d,\n", stats->warning_count);
    fprintf(f, "    \"error_count\": %d,\n", stats->error_count);
    fprintf(f, "    \"start_time\": \"%s\",\n", stats->start_time);
    fprintf(f, "    \"end_time\": \"%s\",\n", stats->end_time);

    double duration = calculate_duration(stats->start_time, stats->end_time);
    fprintf(f, "    \"duration_seconds\": %.2f,\n", duration);
    fprintf(f, "    \"duration_minutes\": %.2f\n", duration / 60.0);
    fprintf(f, "  },\n");

    /* CAST version */
    if (strlen(stats->cast_version.product_name) > 0) {
        fprintf(f, "  \"cast_version\": {\n");
        fprintf(f, "    \"product\": \"%s\",\n", stats->cast_version.product_name);
        fprintf(f, "    \"version\": \"%s\"", stats->cast_version.version);
        if (strlen(stats->cast_version.build) > 0) {
            fprintf(f, ",\n    \"build\": \"%s\"\n", stats->cast_version.build);
        } else {
            fprintf(f, "\n");
        }
        fprintf(f, "  },\n");
    }

    /* Analyzers */
    fprintf(f, "  \"analyzers\": [\n");
    for (int i = 0; i < stats->analyzer_count; i++) {
        fprintf(f, "    {\n");
        fprintf(f, "      \"name\": \"%s\",\n", stats->analyzers[i].name);
        fprintf(f, "      \"version\": \"%s\",\n", stats->analyzers[i].version);
        fprintf(f, "      \"execution_count\": %d\n", stats->analyzers[i].execution_count);
        fprintf(f, "    }%s\n", (i < stats->analyzer_count - 1) ? "," : "");
    }
    fprintf(f, "  ],\n");

    /* Extensions */
    fprintf(f, "  \"extensions\": [\n");
    for (int i = 0; i < stats->extension_count; i++) {
        fprintf(f, "    \"%s\"%s\n",
                stats->extensions[i],
                (i < stats->extension_count - 1) ? "," : "");
    }
    fprintf(f, "  ]\n");

    fprintf(f, "}\n");

    fclose(f);
    printf("Statistics exported to JSON: %s\n", filename);
    return 0;
}
