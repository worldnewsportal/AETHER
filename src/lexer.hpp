#pragma once
#include "token.hpp"
#include <string>
#include <vector>

namespace aether {
struct LexResult {
    std::vector<Token> tokens;
    std::vector<std::string> errors;
};

class Lexer {
public:
    explicit Lexer(std::string source);
    LexResult scan();

private:
    std::string source_;
    std::size_t pos_{0}, line_{1}, column_{1};
    std::vector<std::size_t> indents_{0};
    LexResult result_;
    bool at_line_start_{true};

    char peek(std::size_t lookahead = 0) const;
    char advance();
    bool match(char expected);
    void emit(TokenKind kind, std::string lexeme, SourceLocation start);
    void error(const SourceLocation& at, const std::string& message);
    void scan_identifier(SourceLocation start);
    void scan_number(SourceLocation start);
    void scan_string(SourceLocation start);
    void scan_indentation();
};
}
