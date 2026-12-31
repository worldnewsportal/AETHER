#include "ir.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>

int main(int argc, char** argv) {
    if (argc != 3) {
        std::cerr << "AETHER bootstrap compiler\nUsage: aether <lex|parse|check|ir> <source.ae>\n";
        return 2;
    }
    const std::string command = argv[1];
    if (command != "lex" && command != "parse" && command != "check" && command != "ir") {
        std::cerr << "error: unknown command '" << command << "'\n";
        return 2;
    }
    std::ifstream file(argv[2], std::ios::binary);
    if (!file) {
        std::cerr << "error: cannot open source file: " << argv[2] << "\n";
        return 2;
    }
    std::string source((std::istreambuf_iterator<char>(file)), {});
    aether::Lexer lexer(std::move(source));
    auto lexed = lexer.scan();
    for (const auto& e : lexed.errors) std::cerr << "lex error: " << e << "\n";
    if (!lexed.errors.empty()) return 1;

    if (command == "lex") {
        for (const auto& t : lexed.tokens)
            std::cout << t.location.line << ":" << t.location.column << "  "
                      << aether::token_name(t.kind) << "  " << t.lexeme << "\n";
        return 0;
    }

    aether::Parser parser(std::move(lexed.tokens));
    auto parsed = parser.parse();
    for (const auto& e : parsed.errors) std::cerr << "parse error: " << e << "\n";
    if (!parsed.errors.empty()) return 1;
    if (command == "parse") {
        std::cout << aether::dump_ast(*parsed.module);
        return 0;
    }

    aether::SemanticAnalyzer analyzer;
    auto checked = analyzer.analyze(*parsed.module);
    for (const auto& e : checked.errors) std::cerr << "semantic error: " << e << "\n";
    if (!checked.errors.empty()) return 1;
    if (command == "check") {
        std::cout << "AETHER semantic check: OK\n";
        return 0;
    }

    aether::IRLowerer lowerer;
    auto ir = lowerer.lower(*parsed.module);
    std::cout << aether::dump_ir(ir);
    return ir.errors.empty() ? 0 : 1;
}
