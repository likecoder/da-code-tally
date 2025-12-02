#pragma once

#include "code_parser.h"

// C风格解析器（支持C++、Java、C#等使用//和/* */注释的语言）
class CStyleParser : public CodeParser {
private:
    bool in_multi_line_comment = false;
    
public:
    void parse_line(const std::string& line) override;
    std::string get_language_name() const override { return "C++/Java/C#"; }
};

// Python风格解析器（支持Python、Ruby等使用#单行注释的语言）
class PythonStyleParser : public CodeParser {
private:
    bool in_multi_line_string = false;
    size_t multi_line_quote_count = 0;
    
public:
    void parse_line(const std::string& line) override;
    std::string get_language_name() const override { return "Python/Ruby"; }
};

// Shell风格解析器（支持Bash、Shell等使用#单行注释的脚本语言）
class ShellStyleParser : public CodeParser {
public:
    void parse_line(const std::string& line) override;
    std::string get_language_name() const override { return "Shell/Bash"; }
};
