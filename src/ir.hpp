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
std::string dump_ir(const IRResult& result);
}
