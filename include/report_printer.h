#pragma once

#include "common.h"
#include <unordered_map>
#include <iomanip>
#include <iostream>

class ReportPrinter {
private:
    // 打印分隔线
    static void print_separator(size_t total_width);
    
    // 计算最长字符串长度用于对齐
    static size_t calculate_max_language_name_length(const std::unordered_map<std::string, LineStats>& language_stats);
    
public:
    // 打印详细统计报告
    static void print_report(const std::unordered_map<std::string, LineStats>& language_stats, uint64_t total_files_scanned, uint64_t duplicate_files_skipped);
    
    // 打印简洁统计摘要
    static void print_summary(const LineStats& total_stats);
};
