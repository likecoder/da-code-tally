#include "code_parser.h"
#include "language_parsers.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

void CodeParser::reset_state() {
    current_state = ParserState::NORMAL;
    previous_state = ParserState::NORMAL;
    stats = LineStats{};
}

LineStats CodeParser::parse_file(const std::string& file_path) {
    reset_state();
    
    std::ifstream file(file_path, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << file_path << std::endl;
        return stats;
    }

    std::string line;
    bool has_bom = false;
    
    // 检查UTF-8 BOM
    char bom[3] = {0};
    file.read(bom, 3);
    if (!(bom[0] == (char)0xEF && bom[1] == (char)0xBB && bom[2] == (char)0xBF)) {
        file.seekg(0);
    } else {
        has_bom = true;
    }

    while (std::getline(file, line)) {
        // 处理Windows换行符\r
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        stats.total_files = 1;
        
        // 统计空行
        if (line.empty()) {
            stats.blank_lines++;
            continue;
        }
        
        // 检查是否全是空白字符
        bool all_whitespace = true;
        for (char c : line) {
            if (!std::isspace(static_cast<unsigned char>(c))) {
                all_whitespace = false;
                break;
            }
        }
        
        if (all_whitespace) {
            stats.blank_lines++;
            continue;
        }
        
        // 解析非空行
        parse_line(line);
    }
    
    return stats;
}

std::unique_ptr<CodeParser> CodeParser::create_parser_for_extension(const std::string& extension) {
    std::string ext_lower = extension;
    std::transform(ext_lower.begin(), ext_lower.end(), ext_lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    
    if (ext_lower == "cpp" || ext_lower == "cxx" || ext_lower == "cc" || ext_lower == "c" ||
        ext_lower == "java" || ext_lower == "cs" || ext_lower == "h" || ext_lower == "hpp" ||
        ext_lower == "hxx" || ext_lower == "hh") {
        return std::make_unique<CStyleParser>();
    } else if (ext_lower == "py" || ext_lower == "rb") {
        return std::make_unique<PythonStyleParser>();
    } else if (ext_lower == "sh" || ext_lower == "bash" || ext_lower == "zsh" || ext_lower == "fish") {
        return std::make_unique<ShellStyleParser>();
    }
    
    return nullptr;
}
