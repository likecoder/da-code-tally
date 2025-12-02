#include "cpp_style_parser.h"
#include <fstream>
#include <string>
#include <stdexcept>
#include <unordered_set>

namespace code_tally {

LineStats CppStyleParser::parse_file(const std::string& file_path) const {
    LineStats stats;
    std::ifstream file(file_path);
    
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }
    
    std::string line;
    bool in_multi_comment = false;
    bool is_comment_line = false;
    bool is_code_line = false;
    
    reset_state();
    is_multi_comment_start_ = false;
    is_comment_line_ = false;
    is_code_line_ = false;
    
    while (std::getline(file, line)) {
        stats.total_lines++;
        
        if (is_empty_line(line)) {
            stats.empty_lines++;
            continue;
        }
        
        is_comment_line = false;
        is_code_line = false;
        
        // 如果在多行注释中
        if (state_ == ParserState::MULTI_COMMENT) {
            in_multi_comment = true;
        }
        
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            
            // 如果不在多行注释中，检查单行注释或多行注释开始
            if (state_ != ParserState::MULTI_COMMENT && 
                state_ != ParserState::SINGLE_COMMENT) {
                // 检查单行注释
                if (c == '/' && i + 1 < line.size() && line[i + 1] == '/') {
                    state_ = ParserState::SINGLE_COMMENT;
                    is_comment_line = true;
                    break;
                }
                // 检查多行注释开始
                else if (c == '/' && i + 1 < line.size() && line[i + 1] == '*') {
                    state_ = ParserState::MULTI_COMMENT;
                    is_multi_comment_start_ = true;
                    is_comment_line = true;
                    i++; // 跳过下一个*字符
                    continue;
                }
            }
            
            // 检查多行注释结束
            if (state_ == ParserState::MULTI_COMMENT) {
                if (c == '*' && i + 1 < line.size() && line[i + 1] == '/') {
                    state_ = ParserState::NORMAL;
                    is_multi_comment_start_ = false;
                    i++; // 跳过下一个/字符
                    // 检查多行注释结束后是否还有代码
                    for (size_t j = i + 1; j < line.size(); ++j) {
                        if (!std::isspace(static_cast<unsigned char>(line[j]))) {
                            is_code_line = true;
                            break;
                        }
                    }
                    break;
                }
            }
            
            // 如果不在注释中，则认为是代码
            if (state_ == ParserState::NORMAL) {
                if (!std::isspace(static_cast<unsigned char>(c))) {
                    is_code_line = true;
                }
            }
        }
        
        // 单行注释结束，重置状态
        if (state_ == ParserState::SINGLE_COMMENT) {
            state_ = ParserState::NORMAL;
        }
        
        // 统计行类型
        if (in_multi_comment || is_comment_line) {
            stats.comment_lines++;
            in_multi_comment = state_ == ParserState::MULTI_COMMENT;
        } else if (is_code_line) {
            stats.code_lines++;
        }
    }
    
    file.close();
    return stats;
}

bool CppStyleParser::supports_extension(const std::string& extension) const {
    return static_supports_extension(extension);
}

std::string CppStyleParser::get_language_name() const {
    return "C++/C/Java/C#/JavaScript/TypeScript/Go/Rust";
}

bool CppStyleParser::static_supports_extension(const std::string& extension) {
    const std::unordered_set<std::string> supported_exts = {
        ".cpp", ".cxx", ".cc", ".c", ".h", ".hpp", ".hxx", ".java", ".cs",
        ".js", ".jsx", ".ts", ".tsx", ".go", ".rs" // Rust
    };
    return supported_exts.count(extension) > 0;
}

void CppStyleParser::update_state(char c) const {
    // 这个方法用于状态更新，但当前实现在parse_file中直接处理
}

} // namespace code_tally", \