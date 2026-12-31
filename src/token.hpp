#pragma once
#include <cstddef>
#include <string>
#include <string_view>

namespace aether {
struct SourceLocation {
    std::size_t offset{0};
    std::size_t line{1};
    std::size_t column{1};
};

enum class TokenKind {
    End, Newline, Indent, Dedent,
    Identifier, Integer, Float, String,
    Let, Var, Fn, Trait, Impl, Return, If, Else, While, For, In,
    True, False, And, Or, Not, Class, Struct, Enum, Import, As, Pass,
    Colon, Comma, Dot, LeftParen, RightParen, LeftBracket, RightBracket,
    Plus, Minus, Star, Slash, Percent,
    Equal, EqualEqual, BangEqual, Less, LessEqual, Greater, GreaterEqual,
    Arrow
};

struct Token {
    TokenKind kind{TokenKind::End};
    std::string lexeme;
    SourceLocation location;
};

std::string_view token_name(TokenKind kind);
}
