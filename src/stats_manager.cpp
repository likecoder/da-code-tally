#include "stats_manager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <sstream>
#include <string>

namespace code_tally {

void StatsManager::update_stats(const std::string& language_name, 
                               std::uint64_t code_lines, 
                               std::uint64_t comment_lines, 
                               std::uint64_t empty_lines, 
                               std::uint64_t total_lines) {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    
    auto& stats = language_stats_[language_name];
    stats.language_name = language_name;
    stats.file_count++;
    stats.code_lines += code_lines;
    stats.comment_lines += comment_lines;
    stats.empty_lines += empty_lines;
    stats.total_lines += total_lines;
}

void StatsManager::record_duplicate() {
    duplicated_files_++;
}

LanguageStats StatsManager::get_language_stats(const std::string& language_name) const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    
    auto it = language_stats_.find(language_name);
    if (it != language_stats_.end()) {
        return it->second;
    }
    
    return {};
}

std::unordered_map<std::string, LanguageStats> StatsManager::get_all_language_stats() const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    return language_stats_;
}

GlobalStats StatsManager::get_global_stats() const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    
    GlobalStats global_stats;
    global_stats.duplicated_files = duplicated_files_;
    
    for (const auto& pair : language_stats_) {
        const auto& stats = pair.second;
        global_stats.total_files += stats.file_count;
        global_stats.total_code_lines += stats.code_lines;
        global_stats.total_comment_lines += stats.comment_lines;
        global_stats.total_empty_lines += stats.empty_lines;
        global_stats.total_lines += stats.total_lines;
    }
    
    return global_stats;
}

void StatsManager::clear() {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    language_stats_.clear();
    duplicated_files_ = 0;
}

void StatsManager::print_separator(size_t width) noexcept {
    std::cout << "-" << std::string(width - 1, '-') << "\n";
}

std::string StatsManager::align_string(const std::string& str, size_t width, bool right_align) noexcept {
    if (str.length() >= width) {
        return str.substr(0, width - 3) + "...";
    }
    
    if (right_align) {
        return std::string(width - str.length(), ' ') + str;
    } else {
        return str + std::string(width - str.length(), ' ');
    }
}

std::string StatsManager::format_number(std::uint64_t number) noexcept {
    std::ostringstream oss;
    std::string num_str = std::to_string(number);
    size_t len = num_str.length();
    
    for (size_t i = 0; i < len; ++i) {
        oss << num_str[i];
        if ((len - i - 1) % 3 == 0 && i != len - 1) {
            oss << ',';
        }
    }
    
    return oss.str();
}

void StatsManager::print_report() const {
    std::lock_guard<std::mutex> lock(stats_mutex_);
    
    if (language_stats_.empty()) {
        std::cout << "No files processed." << std::endl;
        return;
    }
    
    // 列宽定义
    const size_t col1_width = 30;  // 语言名称
    const size_t col2_width = 15;  // 文件数量
    const size_t col3_width = 15;  // 代码行数
    const size_t col4_width = 15;  // 注释行数
    const size_t col5_width = 15;  // 空行数
    const size_t col6_width = 15;  // 总行数
    
    // 计算总宽度
    const size_t total_width = col1_width + col2_width + col3_width + col4_width + col5_width + col6_width + 11;
    
    // 打印标题
    print_separator(total_width);
    std::cout << "| " 
              << align_string("Language", col1_width) << " | "
              << align_string("Files", col2_width, true) << " | "
              << align_string("Code Lines", col3_width, true) << " | "
              << align_string("Comments", col4_width, true) << " | "
              << align_string("Empty Lines", col5_width, true) << " | "
              << align_string("Total", col6_width, true) << " |" << std::endl;
    print_separator(total_width);
    
    // 打印每种语言的统计数据
    for (const auto& pair : language_stats_) {
        const auto& stats = pair.second;
        
        std::cout << "| "
                  << align_string(stats.language_name, col1_width) << " | "
                  << align_string(format_number(stats.file_count), col2_width, true) << " | "
                  << align_string(format_number(stats.code_lines), col3_width, true) << " | "
                  << align_string(format_number(stats.comment_lines), col4_width, true) << " | "
                  << align_string(format_number(stats.empty_lines), col5_width, true) << " | "
                  << align_string(format_number(stats.total_lines), col6_width, true) << " |" << std::endl;
    }
    
    print_separator(total_width);
    
    // 打印汇总数据
    GlobalStats global_stats = get_global_stats();
    
    std::cout << "| "
              << align_string("TOTAL", col1_width) << " | "
              << align_string(format_number(global_stats.total_files), col2_width, true) << " | "
              << align_string(format_number(global_stats.total_code_lines), col3_width, true) << " | "
              << align_string(format_number(global_stats.total_comment_lines), col4_width, true) << " | "
              << align_string(format_number(global_stats.total_empty_lines), col5_width, true) << " | "
              << align_string(format_number(global_stats.total_lines), col6_width, true) << " |" << std::endl;
    
    print_separator(total_width);
    
    // 打印重复文件信息
    if (global_stats.duplicated_files > 0) {
        std::cout << std::endl;
        std::cout << "Skipped " << format_number(global_stats.duplicated_files) << " duplicate file(s)." << std::endl;
    }
    
    std::cout << std::endl;
    std::cout << "Code Tally - Efficient Multi-Language Code Line Counter" << std::endl;
    std::cout << "=" << std::string(50, '=') << std::endl;
}

} // namespace code_tally
