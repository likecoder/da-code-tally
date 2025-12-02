#ifndef CODE_TALLY_PYTHON_STYLE_PARSER_H
#define CODE_TALLY_PYTHON_STYLE_PARSER_H

#include "parser.h"
#include <string>

namespace code_tally {

// Python风格解析器（支持#单行注释）
class PythonStyleParser : public LanguageParser, public FSMBaseParser {
public:
    LineStats parse_file(const std::string& file_path) const override;
    bool supports_extension(const std::string& extension) const override;
    std::string get_language_name() const override;
    
    // 静态版本用于文件选择时快速判断
    static bool static_supports_extension(const std::string& extension);
    
protected:
    void update_state(char c) const override;
};

} // namespace code_tally

#endif // CODE_TALLY_PYTHON_STYLE_PARSER_H
