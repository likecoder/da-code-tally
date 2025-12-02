#include "language_parsers.h"
#include <cctype>
#include <algorithm>

// C风格解析器实现
void CStyleParser::parse_line(const std::string& line) {
    size_t i = 0;
    const size_t len = line.size();
    bool has_code = false;
    bool has_comment = false;

    while (i < len) {
        char c = line[i];

        if (in_multi_line_comment) {
            has_comment = true;
            if (c == '*' && i + 1 < len && line[i + 1] == '/') {
                in_multi_line_comment = false;
                i += 2;
            } else {
                i++;
            }
        } else if (current_state == ParserState::STRING_SINGLE) {
            has_code = true;
            if (c == '\\' && i + 1 < len && line[i + 1] == '\'') {
                i += 2;
            } else if (c == '\'') {
                current_state = ParserState::NORMAL;
                i++;
            } else {
                i++;
            }
        } else if (current_state == ParserState::STRING_DOUBLE) {
            has_code = true;
            if (c == '\\' && i + 1 < len && line[i + 1] == '"') {
                i += 2;
            } else if (c == '"') {
                current_state = ParserState::NORMAL;
                i++;
            } else {
                i++;
            }
        } else {
            if (c == '/' && i + 1 < len) {
                if (line[i + 1] == '/') {
                    has_comment = true;
                    break;
                } else if (line[i + 1] == '*') {
                    has_comment = true;
                    in_multi_line_comment = true;
                    i += 2;
                } else {
                    has_code = true;
                    i++;
                }
            } else if (c == '\'') {
                has_code = true;
                current_state = ParserState::STRING_SINGLE;
                i++;
            } else if (c == '"') {
                has_code = true;
                current_state = ParserState::STRING_DOUBLE;
                i++;
            } else {
                if (!std::isspace(static_cast<unsigned char>(c))) {
                    has_code = true;
                }
                i++;
            }
        }
    }

    if (has_code && !has_comment) {
        stats.code_lines++;
    } else if (has_comment && !has_code) {
        stats.comment_lines++;
    } else if (has_code && has_comment) {
        stats.code_lines++;
    }
}

// Python风格解析器实现
void PythonStyleParser::parse_line(const std::string& line) {
    size_t i = 0;
    const size_t len = line.size();
    bool has_code = false;
    bool has_comment = false;

    while (i < len) {
        char c = line[i];

        if (in_multi_line_string) {
            has_code = true;
            if (c == '"' && i + 2 < len && line[i + 1] == '"' && line[i + 2] == '"') {
                in_multi_line_string = false;
                multi_line_quote_count = 0;
                i += 3;
            } else if (c == '\'' && i + 2 < len && line[i + 1] == '\'' && line[i + 2] == '\'') {
                in_multi_line_string = false;
                multi_line_quote_count = 0;
                i += 3;
            } else {
                i++;
            }
        } else {
            if (c == '#' && current_state == ParserState::NORMAL) {
                has_comment = true;
                break;
            } else if (c == '"' && i + 2 < len && line[i + 1] == '"' && line[i + 2] == '"') {
                has_code = true;
                in_multi_line_string = true;
                i += 3;
            } else if (c == '\'' && i + 2 < len && line[i + 1] == '\'' && line[i + 2] == '\'') {
                has_code = true;
                in_multi_line_string = true;
                i += 3;
            } else if (c == '"') {
                has_code = true;
                current_state = (current_state == ParserState::STRING_DOUBLE) ? ParserState::NORMAL : ParserState::STRING_DOUBLE;
                i++;
            } else if (c == '\'') {
                has_code = true;
                current_state = (current_state == ParserState::STRING_SINGLE) ? ParserState::NORMAL : ParserState::STRING_SINGLE;
                i++;
            } else {
                if (!std::isspace(static_cast<unsigned char>(c))) {
                    has_code = true;
                }
                i++;
            }
        }
    }

    if (in_multi_line_string) {
        stats.code_lines++;
    } else if (has_code && !has_comment) {
        stats.code_lines++;
    } else if (has_comment && !has_code) {
        stats.comment_lines++;
    } else if (has_code && has_comment) {
        stats.code_lines++;
    }

    // 重置单行状态
    if (!in_multi_line_string) {
        current_state = ParserState::NORMAL;
    }
}

// Shell风格解析器实现
void ShellStyleParser::parse_line(const std::string& line) {
    size_t i = 0;
    const size_t len = line.size();
    bool has_code = false;
    bool has_comment = false;

    while (i < len) {
        char c = line[i];

        if (current_state == ParserState::STRING_SINGLE) {
            has_code = true;
            if (c == '\\' && i + 1 < len && line[i + 1] == '\'') {
                i += 2;
            } else if (c == '\'') {
                current_state = ParserState::NORMAL;
                i++;
            } else {
                i++;
            }
        } else if (current_state == ParserState::STRING_DOUBLE) {
            has_code = true;
            if (c == '\\' && i + 1 < len && line[i + 1] == '"') {
                i += 2;
            } else if (c == '"') {
                current_state = ParserState::NORMAL;
                i++;
            } else {
                i++;
            }
        } else {
            if (c == '#') {
                has_comment = true;
                break;
            } else if (c == '\'') {
                has_code = true;
                current_state = ParserState::STRING_SINGLE;
                i++;
            } else if (c == '"') {
                has_code = true;
                current_state = ParserState::STRING_DOUBLE;
                i++;
            } else {
                if (!std::isspace(static_cast<unsigned char>(c))) {
                    has_code = true;
                }
                i++;
            }
        }
    }

    if (has_code && !has_comment) {
        stats.code_lines++;
    } else if (has_comment && !has_code) {
        stats.comment_lines++;
    } else if (has_code && has_comment) {
        stats.code_lines++;
    }

    // 重置单行状态
    current_state = ParserState::NORMAL;
}
