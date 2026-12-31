#pragma once
#include "ast.hpp"
#include <string>
#include <utility>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace aether {
struct SemanticResult { std::vector<std::string> errors; };
class SemanticAnalyzer {
public:
    SemanticResult analyze(const Node& module);
private:
    struct Symbol { std::string type; bool mutable_binding{false}; };
    struct TypeConstructorInfo {
        std::vector<std::string> generic_parameters;
        std::vector<std::pair<std::string, std::string>> fields;
    };
    struct FunctionInfo {
        std::vector<std::string> generic_parameters;
        std::unordered_map<std::string, std::vector<std::string>> constraints;
        std::vector<std::string> parameters;
        std::string result{"void"};
    };
    std::vector<std::unordered_map<std::string, Symbol>> scopes_;
    std::unordered_map<std::string, FunctionInfo> functions_;
    std::unordered_map<std::string, TypeConstructorInfo> type_constructors_;
    std::unordered_set<std::string> traits_;
    std::unordered_set<std::string> trait_implementations_;
    std::vector<std::string> errors_;
    std::string current_return_{"void"};
    bool inside_function_{false};
    std::unordered_map<std::string, std::string> current_substitutions_;
    std::unordered_map<std::string, std::vector<std::string>> current_generic_constraints_;
    void error(const Node& node, const std::string& message);
    void push_scope();
    void pop_scope();
    bool define(const std::string& name, Symbol symbol, const Node& node);
    const Symbol* lookup(const std::string& name) const;
    std::string expression_type(const Node& node);
    void statement(const Node& node);
    void predeclare_types(const Node& module);
    void predeclare_traits(const Node& module);
    void predeclare_impls(const Node& module);
    void predeclare_functions(const Node& module);
    void validate_type(const std::string& type, const std::vector<std::string>& generic_parameters, const Node& node);
};
}
