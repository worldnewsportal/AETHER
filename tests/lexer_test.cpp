#include "lexer.hpp"
#include "token.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <string_view>

namespace {
void require(bool condition, std::string_view message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

std::size_t count_kind(const aether::LexResult& result, aether::TokenKind kind) {
    std::size_t count = 0;
    for (const auto& token : result.tokens) {
        if (token.kind == kind) ++count;
    }
    return count;
}

bool has_token(const aether::LexResult& result, aether::TokenKind kind,
               std::string_view lexeme) {
    for (const auto& token : result.tokens) {
        if (token.kind == kind && token.lexeme == lexeme) return true;
    }
    return false;
}
}

int main() {
    {
        const std::string source =
            "fn main():\n"
            "    let value = 42\n"
            "    if value >= 10:\n"
            "        print(\"ready\\n\")\n";
        const auto result = aether::Lexer(source).scan();

        require(result.errors.empty(), "valid nested source has no lexer errors");
        require(count_kind(result, aether::TokenKind::Fn) == 1, "fn keyword");
        require(count_kind(result, aether::TokenKind::Let) == 1, "let keyword");
        require(count_kind(result, aether::TokenKind::If) == 1, "if keyword");
        require(count_kind(result, aether::TokenKind::Indent) == 2,
                "two indentation levels");
        require(count_kind(result, aether::TokenKind::Dedent) == 2,
                "both indentation levels close at EOF");
        require(has_token(result, aether::TokenKind::Integer, "42"),
                "integer literal is preserved");
        require(has_token(result, aether::TokenKind::GreaterEqual, ">="),
                "two-character comparison operator");
        require(has_token(result, aether::TokenKind::String, "ready\n"),
                "escaped newline is decoded in string token");
        require(result.tokens.back().kind == aether::TokenKind::End,
                "stream ends with End token");
    }

    {
        const auto result = aether::Lexer(
            "let ratio = 3.14\n# comment\nlet enabled = true\n").scan();
        require(result.errors.empty(), "float, boolean and comment scan cleanly");
        require(has_token(result, aether::TokenKind::Float, "3.14"),
                "decimal float token");
        require(has_token(result, aether::TokenKind::True, "true"),
                "true keyword token");
        require(count_kind(result, aether::TokenKind::Newline) >= 2,
                "line endings are represented");
    }

    {
        const auto result = aether::Lexer("fn main():\n\tpass\n").scan();
        require(!result.errors.empty(), "tabs in indentation are rejected");
    }

    {
        const auto result = aether::Lexer("let value = \"unfinished\n").scan();
        require(!result.errors.empty(), "unterminated string is rejected");
    }

    {
        const auto result = aether::Lexer("let value = 1 @ 2\n").scan();
        require(!result.errors.empty(), "unexpected source character is rejected");
    }

    {
        const auto result = aether::Lexer("let value = \"bad\\q\"\n").scan();
        require(!result.errors.empty(), "unknown string escape is diagnosed");
    }

    std::cout << "AETHER lexer tests: OK\n";
    return 0;
}
