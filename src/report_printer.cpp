#include "report_printer.h"
#include <iostream>
#include <numeric>
#include <algorithm>

void ReportPrinter::print_separator(size_t total_width) {
    std::cout << "+" << std::string(total_width, '-') << "+" << std::endl;
}

size_t ReportPrinter::calculate_max_language_name_length(const std::unordered_map<std::string, LineStats>& language_stats) {
    size_t max_len = 8; // "Language" 的长度
    for (const auto& [lang, stats] : language_stats) {
        max_len = std::max(max_len, lang.size());
    }
    return max_len;
}

void ReportPrinter::print_report(const std::unordered_map<std::string, LineStats>& language_stats, uint64_t total_files_scanned, uint64_t duplicate_files_skipped) {
    if (language_stats.empty()) {
        std::cout << "No source code files found." << std::endl;
        return;
    }

    size_t max_lang_len = calculate_max_language_name_length(language_stats);
    
    // 计算列宽
    size_t col1_width = max_lang_len + 2;
    size_t col2_width = 12; // Files
    size_t col3_width = 12; // Code
    size_t col4_width = 12; // Comments
    size_t col5_width = 12; // Blanks
    
    size_t total_width = col1_width + col2_width + col3_width + col4_width + col5_width + 4;

    // 打印标题
    std::cout << std::endl;
    std::cout << "==================== Code Tally Statistics ====================" << std::endl;
    std::cout << std::endl;

    // 打印表头
    print_separator(total_width);
    
    std::cout << "| " << std::left << std::setw(col1_width - 1) << "Language"
              << "| " << std::right << std::setw(col2_width - 1) << "Files"
              << "| " << std::right << std::setw(col3_width - 1) << "Code"
              << "| " << std::right << std::setw(col4_width - 1) << "Comments"
              << "| " << std::right << std::setw(col5_width - 1) << "Blanks"
              << "|" << std::endl;
    
    print_separator(total_width);

    // 打印各行数据
    LineStats total_stats;
    
    for (const auto& [lang, stats] : language_stats) {
        total_stats.total_files += stats.total_files;
        total_stats.code_lines += stats.code_lines;
        total_stats.comment_lines += stats.comment_lines;
        total_stats.blank_lines += stats.blank_lines;

        std::cout << "| " << std::left << std::setw(col1_width - 1) << lang
                  << "| " << std::right << std::setw(col2_width - 1) << stats.total_files
                  << "| " << std::right << std::setw(col3_width - 1) << stats.code_lines
                  << "| " << std::right << std::setw(col4_width - 1) << stats.comment_lines
                  << "| " << std::right << std::setw(col5_width - 1) << stats.blank_lines
                  << "|" << std::endl;
    }

    // 打印总计
    print_separator(total_width);
    
    std::cout << "| " << std::left << std::setw(col1_width - 1) << "Total"
              << "| " << std::right << std::setw(col2_width - 1) << total_stats.total_files
              << "| " << std::right << std::setw(col3_width - 1) << total_stats.code_lines
              << "| " << std::right << std::setw(col4_width - 1) << total_stats.comment_lines
              << "| " << std::right << std::setw(col5_width - 1) << total_stats.blank_lines
              << "|" << std::endl;
    
    print_separator(total_width);

    // 打印附加信息
    std::cout << std::endl;
    std::cout << "Scan Summary:" << std::endl;
    std::cout << "  Total files scanned:  " << total_files_scanned << std::endl;
    std::cout << "  Duplicate files skipped: " << duplicate_files_skipped << std::endl;
    std::cout << "  Comment ratio: " << std::fixed << std::setprecision(1) 
              << (total_stats.code_lines > 0 ? (static_cast<double>(total_stats.comment_lines) / total_stats.code_lines * 100) : 0.0) 
              << "%" << std::endl;
    std::cout << std::endl;
}

void ReportPrinter::print_summary(const LineStats& total_stats) {
    std::cout << "Total Statistics:" << std::endl;
    std::cout << "  Files: " << total_stats.total_files << std::endl;
    std::cout << "  Code lines: " << total_stats.code_lines << std::endl;
    std::cout << "  Comment lines: " << total_stats.comment_lines << std::endl;
    std::cout << "  Blank lines: " << total_stats.blank_lines << std::endl;
}
