#include "log_parser.h"
#include "filter.h"
#include "export.h"
#include <dirent.h>
#include <sys/stat.h>

void print_usage(const char* program_name) {
    printf("CAST Log Analyzer v3.0\n\n");
    printf("Usage: %s [OPTIONS]\n\n", program_name);
    printf("Options:\n");
    printf("  -f <file>      Analyze a single log file\n");
    printf("  -d <directory> Analyze all .log files in directory\n");
    printf("  -o <output>    Write report to file (default: stdout)\n");
    printf("  -l <level>     Filter by log level (ERROR, WARNING, INFO)\n");
    printf("  -k <keyword>   Filter by keyword (case-insensitive)\n");
    printf("  -s <time>      Start time filter (YYYY-MM-DD HH:MM:SS.mmm)\n");
    printf("  -e <time>      End time filter (YYYY-MM-DD HH:MM:SS.mmm)\n");
    printf("  --csv <file>   Export statistics to CSV\n");
    printf("  --json <file>  Export statistics to JSON\n");
    printf("  --export-logs <file>  Export log entries to CSV\n");
    printf("  -h, --help     Show this help message\n\n");
    printf("Examples:\n");
    printf("  %s -f analyze.log\n", program_name);
    printf("  %s -d ./logs -o report.txt\n", program_name);
    printf("  %s -f analyze.log -l ERROR --csv stats.csv\n", program_name);
    printf("  %s -f analyze.log -k \"SQL\" --export-logs filtered.csv\n", program_name);
    printf("  %s -d ./logs --json analysis.json\n", program_name);
    printf("\n");
}

int is_log_file(const char* filename) {
    const char* ext = strrchr(filename, '.');
    return ext && strcmp(ext, ".log") == 0;
}

int process_directory(const char* dirpath, AnalysisStats* stats, const FilterConfig* filter) {
    DIR* dir = opendir(dirpath);
    if (!dir) {
        fprintf(stderr, "Error: Cannot open directory %s\n", dirpath);
        return -1;
    }

    struct dirent* entry;
    char filepath[1024];
    int files_processed = 0;

    printf("Scanning directory: %s\n", dirpath);

    while ((entry = readdir(dir)) != NULL) {
        if (is_log_file(entry->d_name)) {
            snprintf(filepath, sizeof(filepath), "%s/%s", dirpath, entry->d_name);

            /* Check if it's a regular file */
            struct stat st;
            if (stat(filepath, &st) == 0 && S_ISREG(st.st_mode)) {
                printf("  Processing: %s\n", entry->d_name);
                if (filter) {
                    if (process_log_file_with_filter(filepath, stats, filter) == 0) {
                        files_processed++;
                    }
                } else {
                    if (process_log_file(filepath, stats) == 0) {
                        files_processed++;
                    }
                }
            }
        }
    }

    closedir(dir);

    printf("Processed %d log files\n\n", files_processed);
    return files_processed > 0 ? 0 : -1;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    const char* input_file = NULL;
    const char* input_dir = NULL;
    const char* output_file = NULL;
    const char* csv_file = NULL;
    const char* json_file = NULL;
    const char* export_logs_file = NULL;

    /* Initialize filter */
    FilterConfig filter;
    init_filter(&filter);
    int use_filter = 0;

    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "-d") == 0 && i + 1 < argc) {
            input_dir = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
        } else if (strcmp(argv[i], "-l") == 0 && i + 1 < argc) {
            filter.min_level = get_log_level(argv[++i]);
            filter.use_level_filter = 1;
            use_filter = 1;
        } else if (strcmp(argv[i], "-k") == 0 && i + 1 < argc) {
            strncpy(filter.keyword, argv[++i], sizeof(filter.keyword) - 1);
            filter.use_keyword_filter = 1;
            use_filter = 1;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            strncpy(filter.start_time, argv[++i], sizeof(filter.start_time) - 1);
            filter.use_time_filter = 1;
            use_filter = 1;
        } else if (strcmp(argv[i], "-e") == 0 && i + 1 < argc) {
            strncpy(filter.end_time, argv[++i], sizeof(filter.end_time) - 1);
            filter.use_time_filter = 1;
            use_filter = 1;
        } else if (strcmp(argv[i], "--csv") == 0 && i + 1 < argc) {
            csv_file = argv[++i];
        } else if (strcmp(argv[i], "--json") == 0 && i + 1 < argc) {
            json_file = argv[++i];
        } else if (strcmp(argv[i], "--export-logs") == 0 && i + 1 < argc) {
            export_logs_file = argv[++i];
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    if (!input_file && !input_dir) {
        fprintf(stderr, "Error: Please specify input file (-f) or directory (-d)\n");
        print_usage(argv[0]);
        return 1;
    }

    /* Print filter info */
    if (use_filter) {
        printf("Applying filters:\n");
        if (filter.use_level_filter) {
            printf("  Level: %s and above\n", log_level_to_string(filter.min_level));
        }
        if (filter.use_keyword_filter) {
            printf("  Keyword: \"%s\"\n", filter.keyword);
        }
        if (filter.use_time_filter) {
            if (strlen(filter.start_time) > 0) {
                printf("  Start time: %s\n", filter.start_time);
            }
            if (strlen(filter.end_time) > 0) {
                printf("  End time: %s\n", filter.end_time);
            }
        }
        printf("\n");
    }

    /* Initialize statistics */
    AnalysisStats stats;
    init_stats(&stats);

    /* Process input */
    int result = 0;
    FilterConfig* filter_ptr = use_filter ? &filter : NULL;

    if (input_file) {
        printf("Analyzing file: %s\n", input_file);
        if (filter_ptr) {
            result = process_log_file_with_filter(input_file, &stats, filter_ptr);
        } else {
            result = process_log_file(input_file, &stats);
        }
        printf("\n");
    } else if (input_dir) {
        result = process_directory(input_dir, &stats, filter_ptr);
    }

    if (result != 0) {
        fprintf(stderr, "Error: Failed to process input\n");
        cleanup_stats(&stats);
        return 1;
    }

    /* Generate report */
    FILE* output = stdout;
    if (output_file) {
        output = fopen(output_file, "w");
        if (!output) {
            fprintf(stderr, "Error: Cannot create output file %s\n", output_file);
            output = stdout;
        } else {
            printf("Report written to: %s\n", output_file);
        }
    }

    print_report(&stats, output);

    if (output != stdout) {
        fclose(output);
    }

    /* Export to CSV if requested */
    if (csv_file) {
        export_stats_to_csv(&stats, csv_file);
    }

    /* Export to JSON if requested */
    if (json_file) {
        export_stats_to_json(&stats, json_file);
    }

    /* Export log entries to CSV if requested */
    if (export_logs_file && input_file) {
        export_log_entries_to_csv(input_file, export_logs_file, filter_ptr);
    } else if (export_logs_file && !input_file) {
        fprintf(stderr, "Warning: --export-logs requires -f option (single file)\n");
    }

    cleanup_stats(&stats);
    return 0;
}
