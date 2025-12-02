#ifndef CODE_TALLY_STATS_MANAGER_H
#define CODE_TALLY_STATS_MANAGER_H

#include <string>
#include <unordered_map>
#include <mutex>
#include <atomic>

namespace code_tally {

// 单语言统计结果
struct LanguageStats {
    std::string language_name;
    std::uint64_t file_count = 0;
    std::uint64_t code_lines = 0;
    std::uint64_t comment_lines = 0;
    std::uint64_t empty_lines = 0;
    std::uint64_t total_lines = 0;
};

// 全局统计结果
struct GlobalStats {
    std::uint64_t total_files = 0;
    std::uint64_t total_code_lines = 0;
    std::uint64_t total_comment_lines = 0;
    std::uint64_t total_empty_lines = 0;
    std::uint64_t total_lines = 0;
    std::uint64_t duplicated_files = 0;
};

class StatsManager {
public:
    StatsManager() = default;
    
    // 禁止拷贝和移动
    StatsManager(const StatsManager&) = delete;
    StatsManager& operator=(const StatsManager&) = delete;
    StatsManager(StatsManager&&) = delete;
    StatsManager& operator=(StatsManager&&) = delete;
    
    // 更新统计数据
    void update_stats(const std::string& language_name, 
                     std::uint64_t code_lines, 
                     std::uint64_t comment_lines, 
                     std::uint64_t empty_lines, 
                     std::uint64_t total_lines);
    
    // 记录重复文件
    void record_duplicate();
    
    // 获取指定语言的统计数据
    LanguageStats get_language_stats(const std::string& language_name) const;
    
    // 获取所有语言的统计数据
    std::unordered_map<std::string, LanguageStats> get_all_language_stats() const;
    
    // 获取全局统计数据
    GlobalStats get_global_stats() const;
    
    // 清空所有统计数据
    void clear();
    
    // 打印统计报告到控制台
    void print_report() const;
    
private:
    mutable std::mutex stats_mutex_;
    std::unordered_map<std::string, LanguageStats> language_stats_;
    std::atomic<std::uint64_t> duplicated_files_ = 0;
    
    // 打印分隔线
    static void print_separator(size_t width) noexcept;
    
    // 对齐字符串
    static std::string align_string(const std::string& str, size_t width, bool right_align = false) noexcept;
    
    // 格式化数字（添加千分位分隔符）
    static std::string format_number(std::uint64_t number) noexcept;
};

} // namespace code_tally

#endif // CODE_TALLY_STATS_MANAGER_H
