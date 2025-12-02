#include "parser.h"
#include <fstream>
#include <string>
#include <cctype>
#include <stdexcept>

namespace code_tally {

void FSMBaseParser::reset_state() const noexcept {
    state_ = ParserState::NORMAL;
}

bool FSMBaseParser::is_empty_line(const std::string& line) noexcept {
    for (char c : line) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

} // namespace code_tally
