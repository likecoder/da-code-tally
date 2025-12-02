#ifndef CODE_TALLY_PARSER_H
#define CODE_TALLY_PARSER_H

#include <string>
#include <cstdint>

namespace code_tally {

// 解析状态枚举
enum class ParserState {
    NORMAL,          // 正常代码状态
    SINGLE_QUOTE,    // 单引号字符串
    DOUBLE_QUOTE,    // 双引号字符串
    ESCAPE_SEQUENCE, // 转义序列
    SINGLE_COMMENT,  // 单行注释
    MULTI_COMMENT    // 多行注释
};

// 统计结果结构体
struct LineStats {
    std::uint64_t code_lines = 0;    // 代码行
    std::uint64_t comment_lines = 0; // 注释行
    std::uint64_t empty_lines = 0;   // 空行
    std::uint64_t total_lines = 0;   // 总行数
};

// 抽象基类：语言解析器
class LanguageParser {
public:
    virtual ~LanguageParser() = default;
    
    // 解析单个文件，返回统计结果
    virtual LineStats parse_file(const std::string& file_path) const = 0;
    
    // 检查是否支持指定文件扩展名
    virtual bool supports_extension(const std::string& extension) const = 0;
    
    // 获取语言名称
    virtual std::string get_language_name() const = 0;
};

// 有限状态机解析引擎基类
class FSMBaseParser {
protected:
    mutable ParserState state_ = ParserState::NORMAL;
    
    // 重置状态机
    void reset_state() const noexcept;
    
    // 根据当前状态和字符更新状态
    virtual void update_state(char c) const = 0;
    
    // 判断行是否为空行
    static bool is_empty_line(const std::string& line) noexcept;
};

} // namespace code_tally

#endif // CODE_TALLY_PARSER_H
