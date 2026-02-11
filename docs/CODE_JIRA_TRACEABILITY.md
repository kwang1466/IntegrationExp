# Code to Jira Traceability Matrix

## 项目概览

本文档展示了代码文件与Jira工作项之间的完整追溯关系，便于理解每个功能的实现位置和对应的需求来源。

---

## 📊 Epic级别的代码映射

### Epic 1: Project Infrastructure Setup (KJRB-1) ✅

**目标**: 搭建项目基础架构

| Jira Issue | 类型 | 实现文件 | 代码位置 |
|------------|------|----------|----------|
| KJRB-6 | Story | 项目目录结构 | src/, include/, docs/, examples/ |
| KJRB-7 | Story | Makefile | [Makefile](../Makefile) |
| KJRB-8 | Story | README文档 | [README.md](../README.md) |

**关键代码**:
```makefile
# Makefile - KJRB-7
CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
TARGET = $(BIN_DIR)/castlog_analyzer.exe
```

---

### Epic 2: Core Log Parsing Engine (KJRB-2) ✅

**目标**: 实现核心日志解析功能

| Jira Issue | 类型 | 实现文件 | 关键函数/结构 |
|------------|------|----------|---------------|
| KJRB-9 | Story | [include/log_parser.h](../include/log_parser.h) | `LogEntry`, `AnalysisStats` 结构体 |
| KJRB-10 | Story | [src/log_parser.c](../src/log_parser.c#L6) | `process_log_file()` - 行6-203 |
| KJRB-11 | Story | [src/log_parser.c](../src/log_parser.c#L6) | `parse_log_line()` - 行6-48 |
| KJRB-12 | Story | [src/log_parser.c](../src/log_parser.c#L107) | `extract_version_info()` - 行107-142 |

**关键数据结构**:
```c
// include/log_parser.h - KJRB-9
typedef struct {
    char timestamp[MAX_TIMESTAMP_LENGTH];
    LogLevel level;
    char message[MAX_MESSAGE_LENGTH];
} LogEntry;

typedef struct {
    int total_lines;
    int info_count;
    int warning_count;
    int error_count;
    char start_time[MAX_TIMESTAMP_LENGTH];
    char end_time[MAX_TIMESTAMP_LENGTH];
    CastVersion cast_version;
    AnalyzerInfo analyzers[32];
    char extensions[256][MAX_EXTENSION_NAME];
    int extension_count;
} AnalysisStats;
```

**核心算法**:
```c
// src/log_parser.c - KJRB-11
int parse_log_line(const char* line, LogEntry* entry) {
    // 解析时间戳（前23个字符）
    strncpy(entry->timestamp, line, 23);

    // 查找日志级别（在[]之间）
    const char* level_start = strchr(line, '[');
    const char* level_end = strchr(line, ']');
    entry->level = get_log_level(level_str);

    // 提取消息内容
    strncpy(entry->message, msg_start, MAX_MESSAGE_LENGTH - 1);
}
```

---

### Epic 3: Filter and Search Capabilities (KJRB-3) ✅

**目标**: 实现过滤和搜索功能

| Jira Issue | 类型 | 实现文件 | 关键函数 | 代码行 |
|------------|------|----------|----------|--------|
| KJRB-13 | Story | [src/filter.c](../src/filter.c#L44) | `matches_filter()` - 级别过滤 | 行44-54 |
| KJRB-14 | Story | [src/filter.c](../src/filter.c#L56) | `compare_timestamps()` - 时间过滤 | 行56-74 |
| KJRB-15 | Story | [src/filter.c](../src/filter.c#L18) | `contains_keyword()` - 关键词搜索 | 行18-41 |
| KJRB-16 | Story | 计划中 | 正则表达式支持 | 未实现 |

**过滤器架构**:
```c
// include/filter.h - KJRB-3
typedef struct {
    LogLevel min_level;          // KJRB-13: 级别过滤
    char keyword[256];           // KJRB-15: 关键词过滤
    char start_time[MAX_TIMESTAMP_LENGTH];  // KJRB-14: 开始时间
    char end_time[MAX_TIMESTAMP_LENGTH];    // KJRB-14: 结束时间
    int use_level_filter;
    int use_keyword_filter;
    int use_time_filter;
} FilterConfig;
```

**过滤逻辑**:
```c
// src/filter.c - KJRB-13, KJRB-14, KJRB-15
int matches_filter(const LogEntry* entry, const FilterConfig* filter) {
    // KJRB-13: 级别过滤
    if (filter->use_level_filter) {
        if (filter->min_level == LOG_LEVEL_ERROR &&
            entry->level != LOG_LEVEL_ERROR) {
            return 0;
        }
    }

    // KJRB-14: 时间过滤
    if (filter->use_time_filter) {
        if (compare_timestamps(entry->timestamp, filter->start_time) < 0)
            return 0;
    }

    // KJRB-15: 关键词过滤
    if (filter->use_keyword_filter) {
        if (!contains_keyword(entry->message, filter->keyword))
            return 0;
    }

    return 1;
}
```

---

### Epic 4: Statistics and Reporting (KJRB-4) ✅

**目标**: 实现统计和多格式导出

| Jira Issue | 类型 | 实现文件 | 关键函数 | 代码行 |
|------------|------|----------|----------|--------|
| KJRB-17 | Story | [src/export.c](../src/export.c#L35) | `export_stats_to_csv()` | 行35-101 |
| KJRB-18 | Story | [src/log_parser.c](../src/log_parser.c#L320) | `print_report()` | 行320-391 |
| KJRB-19 | Story | [src/export.c](../src/export.c#L103) | `export_log_entries_to_csv()` | 行103-148 |
| - | Story | [src/export.c](../src/export.c#L150) | `export_stats_to_json()` | 行150-233 |

**导出功能架构**:
```c
// src/export.c - KJRB-17, KJRB-19
// CSV导出统计信息
int export_stats_to_csv(const AnalysisStats* stats, const char* filename) {
    fprintf(f, "Metric,Value\n");
    fprintf(f, "Total Log Lines,%d\n", stats->total_lines);
    fprintf(f, "INFO Count,%d\n", stats->info_count);
    // ...输出所有统计数据
}

// CSV导出日志条目
int export_log_entries_to_csv(const char* input_file,
                                const char* output_file,
                                const FilterConfig* filter) {
    fprintf(out, "Timestamp,Level,Message\n");
    // 逐行读取并导出
}

// JSON导出
int export_stats_to_json(const AnalysisStats* stats, const char* filename) {
    fprintf(f, "{\n");
    fprintf(f, "  \"summary\": {...},\n");
    fprintf(f, "  \"analyzers\": [...],\n");
    fprintf(f, "  \"extensions\": [...]\n");
    fprintf(f, "}\n");
}
```

---

## 🔍 详细代码追溯

### 核心模块: main.c

**涉及的所有Epic和Story**:

```c
// src/main.c - 集成所有功能模块

// KJRB-1, KJRB-7: 命令行解析
void print_usage(const char* program_name) {
    printf("CAST Log Analyzer v3.0\n\n");
    // 显示所有选项
}

int main(int argc, char* argv[]) {
    // KJRB-3, KJRB-13, KJRB-14, KJRB-15: 初始化过滤器
    FilterConfig filter;
    init_filter(&filter);

    // KJRB-3: 解析过滤参数
    if (strcmp(argv[i], "-l") == 0) {
        filter.min_level = get_log_level(argv[++i]);  // KJRB-13
    }
    if (strcmp(argv[i], "-k") == 0) {
        strncpy(filter.keyword, argv[++i], ...);      // KJRB-15
    }
    if (strcmp(argv[i], "-s") == 0) {
        strncpy(filter.start_time, argv[++i], ...);   // KJRB-14
    }

    // KJRB-2, KJRB-10: 处理输入
    if (input_file) {
        result = process_log_file(input_file, &stats);
    }

    // KJRB-4, KJRB-18: 生成报告
    print_report(&stats, output);

    // KJRB-4, KJRB-17: 导出CSV
    if (csv_file) {
        export_stats_to_csv(&stats, csv_file);
    }

    // KJRB-4: 导出JSON
    if (json_file) {
        export_stats_to_json(&stats, json_file);
    }

    // KJRB-4, KJRB-19: 导出日志条目
    if (export_logs_file) {
        export_log_entries_to_csv(input_file, export_logs_file, filter_ptr);
    }
}
```

---

## 📁 文件级别的完整映射

### 头文件 (include/)

| 文件 | 相关Epic | 相关Stories | 主要内容 |
|------|----------|-------------|----------|
| log_parser.h | Epic 2 | KJRB-9, KJRB-10, KJRB-11 | 数据结构、函数原型 |
| filter.h | Epic 3 | KJRB-13, KJRB-14, KJRB-15 | 过滤器配置和API |
| export.h | Epic 4 | KJRB-17, KJRB-19 | 导出函数声明 |

### 源文件 (src/)

| 文件 | 行数 | 相关Epic | 相关Stories | 主要功能 |
|------|------|----------|-------------|----------|
| log_parser.c | 391 | Epic 2 | KJRB-9, KJRB-10, KJRB-11, KJRB-12 | 核心解析引擎 |
| filter.c | 210 | Epic 3 | KJRB-13, KJRB-14, KJRB-15 | 过滤功能实现 |
| export.c | 233 | Epic 4 | KJRB-17, KJRB-18, KJRB-19 | 导出功能实现 |
| main.c | 200 | All Epics | 所有Stories | 主程序和CLI |

---

## 🎯 功能到代码的快速索引

### 用户想要...

#### 1. 解析日志文件
- **Jira**: KJRB-2, KJRB-10, KJRB-11
- **代码**: `src/log_parser.c:process_log_file()`
- **使用**: `./castlog_analyzer -f logfile.log`

#### 2. 过滤错误日志
- **Jira**: KJRB-3, KJRB-13
- **代码**: `src/filter.c:matches_filter()` (行44-54)
- **使用**: `./castlog_analyzer -f logfile.log -l ERROR`

#### 3. 搜索关键词
- **Jira**: KJRB-3, KJRB-15
- **代码**: `src/filter.c:contains_keyword()` (行18-41)
- **使用**: `./castlog_analyzer -f logfile.log -k "SQL"`

#### 4. 导出为CSV
- **Jira**: KJRB-4, KJRB-17
- **代码**: `src/export.c:export_stats_to_csv()` (行35-101)
- **使用**: `./castlog_analyzer -f logfile.log --csv stats.csv`

#### 5. 导出为JSON
- **Jira**: KJRB-4
- **代码**: `src/export.c:export_stats_to_json()` (行150-233)
- **使用**: `./castlog_analyzer -f logfile.log --json stats.json`

---

## 📈 开发时间线

```
2026-02-11  Epic 1 & 2 (v1.0) → Commit 4503fdd
  ├─ KJRB-1: 项目基础架构
  ├─ KJRB-2: 核心解析引擎
  ├─ 文件: Makefile, README.md, src/log_parser.c, include/log_parser.h
  └─ 功能: 基本日志解析和统计

2026-02-11  Epic 3 (v2.0) → Commit a8b425b
  ├─ KJRB-3: 过滤和搜索功能
  ├─ 文件: src/filter.c, include/filter.h, src/main.c (更新)
  └─ 功能: 级别过滤、关键词搜索、时间范围过滤

2026-02-11  Epic 4 (v3.0) → Commit 88ab22e
  ├─ KJRB-4: 统计和报告功能
  ├─ 文件: src/export.c, include/export.h, src/main.c (更新)
  └─ 功能: CSV导出、JSON导出、日志条目导出

2026-02-11  文档完善 → Commit 200031d
  ├─ KJRB-8: 文档编写
  ├─ 文件: docs/USER_GUIDE.md, docs/PROJECT_SUMMARY.md, README.md (更新)
  └─ 功能: 完整的用户指南和项目总结
```

---

## 🔗 Git提交到Jira的映射

### Commit 4503fdd - Initial commit: CAST Log Analyzer v1.0
- **相关Issues**: KJRB-1, KJRB-2, KJRB-6, KJRB-7, KJRB-9, KJRB-10, KJRB-11
- **文件**: 8个文件，3220行新增
- **GitHub**: https://github.com/kwang1466/IntegrationExp/commit/4503fdd

### Commit a8b425b - feat: Add filtering capabilities (v2.0)
- **相关Issues**: KJRB-3, KJRB-13, KJRB-14, KJRB-15
- **文件**: 5个文件，360行新增
- **GitHub**: https://github.com/kwang1466/IntegrationExp/commit/a8b425b

### Commit 88ab22e - feat: Add export capabilities (v3.0)
- **相关Issues**: KJRB-4, KJRB-17, KJRB-18, KJRB-19
- **文件**: 6个文件，1247行新增
- **GitHub**: https://github.com/kwang1466/IntegrationExp/commit/88ab22e

### Commit 200031d - docs: Add comprehensive documentation
- **相关Issues**: KJRB-8
- **文件**: 3个文件，594行新增
- **GitHub**: https://github.com/kwang1466/IntegrationExp/commit/200031d

---

## 📋 测试覆盖率

| Epic | Story | 测试文件 | 测试方法 |
|------|-------|----------|----------|
| Epic 2 | KJRB-10, KJRB-11 | examples/sqlanalyzer.log | 实际CAST日志文件测试 |
| Epic 3 | KJRB-13 | 命令行测试 | `-l ERROR` 过滤测试 |
| Epic 3 | KJRB-15 | 命令行测试 | `-k "SQL"` 关键词测试 |
| Epic 4 | KJRB-17 | examples/stats.csv | CSV导出验证 |
| Epic 4 | KJRB-19 | examples/stats.json | JSON导出验证 |

---

## 📚 相关文档

- **用户指南**: [docs/USER_GUIDE.md](USER_GUIDE.md)
- **项目总结**: [docs/PROJECT_SUMMARY.md](PROJECT_SUMMARY.md)
- **README**: [../README.md](../README.md)
- **Jira项目**: https://testcasthighlight.atlassian.net/jira/software/projects/KJRB

---

*本文档由自动化脚本生成，持续更新。最后更新: 2026-02-11*
