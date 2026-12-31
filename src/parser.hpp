#pragma once
#include "ast.hpp"
#include "token.hpp"
#include <memory>
#include <string>
#include <vector>

namespace aether {
struct ParseResult {
    std::unique_ptr<Node> module;
    std::vector<std::string> errors;
};
class Parser {
public:
    explicit Parser(std::vector<Token> tokens);
    ParseResult parse();
private:
    std::vector<Token> tokens_;
    std::size_t current_{0};
    std::vector<std::string> errors_;
    const Token& peek() const;
    const Token& previous() const;
    bool check(TokenKind kind) const;
    bool match(TokenKind kind);
    const Token& advance();
    const Token& consume(TokenKind kind, const std::string& message);
    void synchronize();
    std::unique_ptr<Node> statement();
    std::unique_ptr<Node> declaration();
    std::unique_ptr<Node> function_decl();
    std::unique_ptr<Node> struct_decl();
    std::unique_ptr<Node> trait_decl();
    std::unique_ptr<Node> impl_decl();
    std::unique_ptr<Node> binding_decl(bool mutable_binding);
    std::unique_ptr<Node> if_stmt();
    std::unique_ptr<Node> while_stmt();
    std::unique_ptr<Node> return_stmt();
    std::unique_ptr<Node> suite();
    std::string type_name();
    std::unique_ptr<Node> expression();
    std::unique_ptr<Node> parse_precedence(int minimum);
    bool explicit_generic_call_ahead() const;
    std::unique_ptr<Node> unary();
    std::unique_ptr<Node> primary();
    int precedence(TokenKind kind) const;
    std::unique_ptr<Node> make_binary(std::unique_ptr<Node> left, const Token& op, std::unique_ptr<Node> right);
};
std::string dump_ast(const Node& node, int depth = 0);
}
