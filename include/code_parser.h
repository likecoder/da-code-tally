#pragma once

#include "common.h"
#include <string>
#include <memory>

// 解析器抽象基类
class CodeParser {
protected:
    ParserState current_state = ParserState::NORMAL;
    ParserState previous_state = ParserState::NORMAL;
    LineStats stats;
    
    // 重置解析器状态
    virtual void reset_state();
    
public:
    CodeParser() = default;
    virtual ~CodeParser() = default;
    
    // 解析整个文件
    virtual LineStats parse_file(const std::string& file_path);
    
    // 解析单行内容（核心FSM实现）
    virtual void parse_line(const std::string& line) = 0;
    
    // 获取解析器对应的语言名称
    virtual std::string get_language_name() const = 0;
    
    // 创建对应扩展名的解析器
    static std::unique_ptr<CodeParser> create_parser_for_extension(const std::string& extension);
};
