#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

// 统计结果结构体
struct LineStats {
    uint64_t total_files = 0;
    uint64_t code_lines = 0;
    uint64_t comment_lines = 0;
    uint64_t blank_lines = 0;
};

// 文件信息结构体
struct FileInfo {
    std::string file_path;
    std::string language;
};

// 有限状态机状态枚举
enum class ParserState {
    NORMAL,        // 普通代码状态
    STRING_SINGLE, // 单引号字符串
    STRING_DOUBLE, // 双引号字符串
    COMMENT_LINE,  // 单行注释
    COMMENT_MULTI  // 多行注释
};

// 语言扩展名映射
extern const std::unordered_map<std::string, std::vector<std::string>> LANGUAGE_EXTENSIONS;

// 需要排除的目录
extern const std::vector<std::string> EXCLUDED_DIRECTORIES;

// 需要排除的文件扩展名（二进制文件）
extern const std::vector<std::string> EXCLUDED_EXTENSIONS;
