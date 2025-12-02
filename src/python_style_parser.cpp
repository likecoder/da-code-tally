#include "python_style_parser.h"
#include <fstream>
#include <string>
#include <stdexcept>
#include <unordered_set>

namespace code_tally {

LineStats PythonStyleParser::parse_file(const std::string& file_path) const {
    LineStats stats;
    std::ifstream file(file_path);
    
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + file_path);
    }
    
    std::string line;
    reset_state();
    
    while (std::getline(file, line)) {
        stats.total_lines++;
        
        if (is_empty_line(line)) {
            stats.empty_lines++;
            continue;
        }
        
        bool is_comment_line = false;
        bool is_code_line = false;
        bool in_string = false;
        char quote_char = '\0';
        bool escaped = false;
        
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            
            // 处理字符串和转义序列
            if (!escaped) {
                if (c == '\\') {
                    escaped = true;
                    continue;
                }
                if (!in_string && (c == '"' || c == '\'')) {
                    in_string = true;
                    quote_char = c;
                    continue;
                } else if (in_string && c == quote_char) {
                    in_string = false;
                    quote_char = '\0';
                    continue;
                }
            } else {
                escaped = false;
            }
            
            // 如果不在字符串中，检查单行注释
            if (!in_string && c == '#') {
                is_comment_line = true;
                break;
            }
            
            // 如果不在注释中且是有效字符，则认为是代码
            if (!is_comment_line && !std::isspace(static_cast<unsigned char>(c))) {
                is_code_line = true;
            }
        }
        
        // 统计行类型
        if (is_comment_line) {
            stats.comment_lines++;
        } else if (is_code_line) {
            stats.code_lines++;
        }
    }
    
    file.close();
    return stats;
}

bool PythonStyleParser::supports_extension(const std::string& extension) const {
    return static_supports_extension(extension);
}

bool PythonStyleParser::static_supports_extension(const std::string& extension) {
    const std::unordered_set<std::string> supported_exts = {
        ".py", ".sh", ".bash", ".zsh", ".fish", ".ps1", ".cmd", ".bat",
        ".rb", ".pl", ".pm", ".perl", ".lua", ".php", ".r", ".m", ".matlab"
    };
    return supported_exts.count(extension) > 0;
}

std::string PythonStyleParser::get_language_name() const {
    return "Python/Shell Style";
}

void PythonStyleParser::update_state(char c) const {
    // 这个方法用于状态更新，但当前实现在parse_file中直接处理
}

} // namespace code_tally
