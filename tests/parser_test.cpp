#include "lexer.hpp"
#include "parser.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

aether::ParseResult parse_source(std::string source) {
    auto lexed = aether::Lexer(std::move(source)).scan();
    require(lexed.errors.empty(), "test source must lex successfully");
    return aether::Parser(std::move(lexed.tokens)).parse();
}
}

int main() {
    {
        auto result = parse_source(
            "fn add(left: i64, right: i64) -> i64:\n"
            "    let total = left + right\n"
            "    return total\n"
            "fn main():\n"
            "    let answer = add(20, 22)\n"
            "    if answer >= 42:\n"
            "        print(answer)\n");

        require(result.errors.empty(), "valid functions and nested statements parse");
        require(result.module != nullptr, "parser returns a module");
        require(result.module->kind == aether::NodeKind::Module, "root is Module");
        require(result.module->children.size() == 2, "both functions are present");
        require(result.module->children[0]->kind == aether::NodeKind::Function,
                "first declaration is a function");
        require(result.module->children[0]->children.size() == 3,
                "function contains two parameters and a body");
        require(result.module->children[1]->children.size() == 1,
                "main has one body block");
    }

    {
        auto result = parse_source("fn main(:\n    let x = 1\n");
        require(!result.errors.empty(), "malformed parameter list produces diagnostics");
    }

    {
        auto result = parse_source("let value = (1 + 2\n");
        require(!result.errors.empty(), "unclosed parenthesis produces diagnostics");
    }

    {
        auto result = parse_source("fn main():\n    var count = 1\n    count = count + 1\n");
        require(result.errors.empty(), "assignment statement parses");
        const auto& body = *result.module->children[0]->children[0];
        require(body.children.size() == 2, "declaration and assignment are retained");
        require(body.children[1]->kind == aether::NodeKind::AssignStmt, "assignment has a dedicated AST node");
    }

    std::cout << "AETHER parser tests: OK\n";
    return 0;
}
