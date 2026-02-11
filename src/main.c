#include "log_parser.h"
#include <dirent.h>
#include <sys/stat.h>

void print_usage(const char* program_name) {
    printf("CAST Log Analyzer v1.0\n\n");
    printf("Usage: %s [OPTIONS]\n\n", program_name);
    printf("Options:\n");
    printf("  -f <file>      Analyze a single log file\n");
    printf("  -d <directory> Analyze all .log files in directory\n");
    printf("  -o <output>    Write report to file (default: stdout)\n");
    printf("  -h, --help     Show this help message\n\n");
    printf("Examples:\n");
    printf("  %s -f analyze.log\n", program_name);
    printf("  %s -d ./logs -o report.txt\n", program_name);
    printf("\n");
}

int is_log_file(const char* filename) {
    const char* ext = strrchr(filename, '.');
    return ext && strcmp(ext, ".log") == 0;
}

int process_directory(const char* dirpath, AnalysisStats* stats) {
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
                if (process_log_file(filepath, stats) == 0) {
                    files_processed++;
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

    /* Parse command line arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            input_file = argv[++i];
        } else if (strcmp(argv[i], "-d") == 0 && i + 1 < argc) {
            input_dir = argv[++i];
        } else if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            output_file = argv[++i];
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

    /* Initialize statistics */
    AnalysisStats stats;
    init_stats(&stats);

    /* Process input */
    int result = 0;
    if (input_file) {
        printf("Analyzing file: %s\n\n", input_file);
        result = process_log_file(input_file, &stats);
    } else if (input_dir) {
        result = process_directory(input_dir, &stats);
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

    cleanup_stats(&stats);
    return 0;
}
