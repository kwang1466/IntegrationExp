# Code to Jira Mapping Report

Generated: 2026-02-11 15:10:05

Repository: https://github.com/kwang1466/IntegrationExp

## File to Jira Issues Mapping

### docs/

- **docs/PROJECT_SUMMARY.md**
  - Related Issues: KJRB-8
- **docs/USER_GUIDE.md**
  - Related Issues: KJRB-8

### examples/

- **examples/full_analysis_report.txt**
  - Related Issues: KJRB-13, KJRB-14, KJRB-15, KJRB-3
- **examples/report.txt**
  - Related Issues: KJRB-13, KJRB-14, KJRB-15, KJRB-3
- **examples/runanalysis.log**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9
- **examples/sample.log**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9
- **examples/sql_logs.csv**
  - Related Issues: KJRB-17, KJRB-18, KJRB-19, KJRB-4
- **examples/sqlanalyzer.log**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9
- **examples/stats.csv**
  - Related Issues: KJRB-17, KJRB-18, KJRB-19, KJRB-4
- **examples/stats.json**
  - Related Issues: KJRB-17, KJRB-18, KJRB-19, KJRB-4

### include/

- **include/export.h**
  - Related Issues: KJRB-17, KJRB-18, KJRB-19, KJRB-4
- **include/filter.h**
  - Related Issues: KJRB-13, KJRB-14, KJRB-15, KJRB-3
- **include/log_parser.h**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9

### root/

- **Makefile**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9
- **README.md**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-8, KJRB-9

### src/

- **src/export.c**
  - Related Issues: KJRB-17, KJRB-18, KJRB-19, KJRB-4
- **src/filter.c**
  - Related Issues: KJRB-13, KJRB-14, KJRB-15, KJRB-3
- **src/log_parser.c**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-2, KJRB-6, KJRB-7, KJRB-9
- **src/main.c**
  - Related Issues: KJRB-1, KJRB-10, KJRB-11, KJRB-13, KJRB-14, KJRB-15, KJRB-17, KJRB-18, KJRB-19, KJRB-2, KJRB-3, KJRB-4, KJRB-6, KJRB-7, KJRB-9

## Version to Features Mapping

### v1.0 - Foundation
- **Jira Issues**: KJRB-1, KJRB-2, KJRB-6, KJRB-7, KJRB-9, KJRB-10, KJRB-11
- **Files**: src/log_parser.c, include/log_parser.h, src/main.c, Makefile, README.md

### v2.0 - Filtering
- **Jira Issues**: KJRB-3, KJRB-13, KJRB-14, KJRB-15
- **Files**: src/filter.c, include/filter.h, src/main.c (updated)

### v3.0 - Export
- **Jira Issues**: KJRB-4, KJRB-17, KJRB-18, KJRB-19
- **Files**: src/export.c, include/export.h, src/main.c (updated)

