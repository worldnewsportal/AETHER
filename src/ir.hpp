#pragma once
#include "ast.hpp"
#include <string>
#include <vector>

namespace aether {
struct IRResult {
    std::vector<std::string> instructions;
    std::vector<std::string> errors;
};
class IRLowerer {
public:
    IRResult lower(const Node& module);
private:
    std::vector<std::string> code_;
    std::vector<std::string> errors_;
    std::size_t next_register_{0};
    std::size_t next_label_{0};
    std::string temporary();
    std::string label();
    void emit(std::string instruction);
    std::string expression(const Node& node);
    void statement(const Node& node);
    void block(const Node& node);
};

// Structural verifier for the current textual AIR prototype.
std::vector<std::string> verify_ir(const std::vector<std::string>& instructions);

// Typed AIR verifier for explicitly typed instructions (for example add.i64,
// cmp.lt.f64 and and.bool). This is a strict validation layer for the typed
// instruction subset; the current lowerer does not yet emit all typed forms.
std::vector<std::string> verify_typed_ir(const std::vector<std::string>& instructions);
std::string dump_ir(const IRResult& result);
}
