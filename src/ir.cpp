#include "ir.hpp"
#include <cctype>
#include <sstream>
#include <string_view>
#include <unordered_set>
#include <utility>

namespace aether {
namespace {
std::string trim(std::string_view value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos) return {};
    const auto last = value.find_last_not_of(" \t\r\n");
    return std::string(value.substr(first, last - first + 1));
}
bool register_token(std::string_view text, std::size_t start, std::size_t& end) {
    if (start + 2 >= text.size() || text[start] != '%' || text[start + 1] != 't' ||
        !std::isdigit(static_cast<unsigned char>(text[start + 2]))) return false;
    end = start + 3;
    while (end < text.size() && std::isdigit(static_cast<unsigned char>(text[end]))) ++end;
    return true;
}
std::string branch_target(std::string_view line, std::size_t ordinal) {
    const auto first_space = line.find(' ');
    if (first_space == std::string_view::npos) return {};
    auto rest = line.substr(first_space + 1);
    std::size_t item = 0;
    while (true) {
        const auto comma = rest.find(',');
        const auto part = trim(rest.substr(0, comma));
        if (item == ordinal) return part;
        if (comma == std::string_view::npos) break;
        rest.remove_prefix(comma + 1);
        ++item;
    }
    return {};
}
}
std::string IRLowerer::temporary() { return "%t" + std::to_string(next_register_++); }
std::string IRLowerer::label() { return "L" + std::to_string(next_label_++); }
void IRLowerer::emit(std::string instruction) { code_.push_back(std::move(instruction)); }

std::string IRLowerer::expression(const Node& n) {
    const auto out = temporary();
    switch (n.kind) {
    case NodeKind::Integer: emit(out + " = const.i64 " + n.value); break;
    case NodeKind::Float: emit(out + " = const.f64 " + n.value); break;
    case NodeKind::String: emit(out + " = const.string " + n.value); break;
    case NodeKind::Boolean: emit(out + " = const.bool " + n.value); break;
    case NodeKind::Identifier: emit(out + " = load " + n.value); break;
    case NodeKind::UnaryExpr: {
        const auto value = expression(*n.children[0]);
        emit(out + " = " + (n.value == "not" ? "not" : "neg") + " " + value);
        break;
    }
    case NodeKind::BinaryExpr: {
        const auto left = expression(*n.children[0]);
        const auto right = expression(*n.children[1]);
        std::string op = n.value;
        if (op == "+") op = "add"; else if (op == "-") op = "sub";
        else if (op == "*") op = "mul"; else if (op == "/") op = "div";
        else if (op == "%") op = "rem"; else if (op == "==") op = "cmp.eq";
        else if (op == "!=") op = "cmp.ne"; else if (op == "<") op = "cmp.lt";
        else if (op == "<=") op = "cmp.le"; else if (op == ">") op = "cmp.gt";
        else if (op == ">=") op = "cmp.ge"; else if (op == "and") op = "and";
        else if (op == "or") op = "or";
        emit(out + " = " + op + " " + left + ", " + right);
        break;
    }
    case NodeKind::CallExpr: {
        if (n.children.empty()) { errors_.push_back("IR: call node has no callee"); return out; }
        const auto& callee = *n.children[0];
        if (callee.kind != NodeKind::Identifier) {
            errors_.push_back("IR: only named calls are supported");
            return out;
        }
        std::string args;
        for (std::size_t i = 1; i < n.children.size(); ++i) {
            if (i > 1) args += ", ";
            args += expression(*n.children[i]);
        }
        if (callee.value == "print") emit("call void @print(" + args + ")");
        else emit(out + " = call @" + callee.value + "(" + args + ")");
        break;
    }
    default:
        errors_.push_back("IR: unsupported expression node " + std::string(node_name(n.kind)));
        emit(out + " = poison");
        break;
    }
    return out;
}
void IRLowerer::block(const Node& n) {
    for (const auto& child : n.children) statement(*child);
}
void IRLowerer::statement(const Node& n) {
    switch (n.kind) {
    case NodeKind::Module:
    case NodeKind::Block: block(n); break;
    case NodeKind::LetDecl:
    case NodeKind::VarDecl: {
        const auto value = expression(*n.children[0]);
        const auto colon = n.value.find(':');
        const auto name = n.value.substr(0, colon);
        emit("store " + name + ", " + value);
        break;
    }
    case NodeKind::Function: {
        const auto arrow = n.value.find("->");
        const auto name = n.value.substr(0, arrow);
        emit("func.begin @" + name);
        for (const auto& child : n.children) {
            if (child->kind == NodeKind::Parameter) {
                const auto colon = child->value.find(':');
                emit("param " + child->value.substr(0, colon));
            }
        }
        for (const auto& child : n.children)
            if (child->kind == NodeKind::Block) block(*child);
        emit("func.end @" + name);
        break;
    }
    case NodeKind::ReturnStmt:
        if (n.children.empty()) emit("ret");
        else emit("ret " + expression(*n.children[0]));
        break;
    case NodeKind::ExprStmt:
        (void)expression(*n.children[0]);
        break;
    case NodeKind::IfStmt: {
        const auto condition = expression(*n.children[0]);
        const auto then_label = label();
        const auto end_label = label();
        const bool has_else = n.children.size() > 2;
        const auto else_label = has_else ? label() : end_label;
        emit("br_if " + condition + ", " + then_label + ", " + else_label);
        emit(then_label + ":");
        block(*n.children[1]);
        if (has_else) emit("br " + end_label);
        if (has_else) {
            emit(else_label + ":");
            block(*n.children[2]);
        }
        emit(end_label + ":");
        break;
    }
    case NodeKind::WhileStmt: {
        const auto head = label();
        const auto body_label = label();
        const auto end = label();
        emit("br " + head);
        emit(head + ":");
        const auto condition = expression(*n.children[0]);
        emit("br_if " + condition + ", " + body_label + ", " + end);
        emit(body_label + ":");
        block(*n.children[1]);
        emit("br " + head);
        emit(end + ":");
        break;
    }
    default:
        errors_.push_back("IR: unsupported statement node " + std::string(node_name(n.kind)));
        break;
    }
}
IRResult IRLowerer::lower(const Node& module) {
    code_.clear(); errors_.clear(); next_register_ = 0; next_label_ = 0;
    emit("module @aether");
    statement(module);
    auto verification_errors = verify_ir(code_);
    errors_.insert(errors_.end(), verification_errors.begin(), verification_errors.end());
    return {code_, errors_};
}

std::vector<std::string> verify_ir(const std::vector<std::string>& instructions) {
    std::vector<std::string> errors;
    std::unordered_set<std::string> labels;
    std::unordered_set<std::string> defined_registers;
    std::unordered_set<std::string> referenced_labels;
    std::string active_function;
    bool saw_module = false;

    for (std::size_t i = 0; i < instructions.size(); ++i) {
        const auto line = trim(instructions[i]);
        const auto where = "IR line " + std::to_string(i + 1) + ": ";
        if (line.empty()) continue;
        if (line.rfind("module @", 0) == 0) {
            if (saw_module || i != 0) errors.push_back(where + "unexpected or duplicate module header");
            saw_module = true;
            continue;
        }
        if (line.rfind("func.begin @", 0) == 0) {
            const auto name = line.substr(12);
            if (!active_function.empty()) errors.push_back(where + "nested function definition");
            if (name.empty()) errors.push_back(where + "function name is missing");
            active_function = name;
            continue;
        }
        if (line.rfind("func.end @", 0) == 0) {
            const auto name = line.substr(10);
            if (active_function.empty()) errors.push_back(where + "function end without function begin");
            else if (name != active_function) errors.push_back(where + "function end does not match function begin");
            active_function.clear();
            continue;
        }
        if (line.back() == ':' && line.find(' ') == std::string::npos) {
            const auto name = line.substr(0, line.size() - 1);
            if (name.empty()) errors.push_back(where + "empty label");
            else if (!labels.insert(name).second) errors.push_back(where + "duplicate label '" + name + "'");
            continue;
        }

        const auto equals = line.find(" = ");
        std::string_view uses(line);
        std::string destination;
        if (equals != std::string::npos) {
            destination = trim(std::string_view(line).substr(0, equals));
            std::size_t destination_end = 0;
            const bool valid_destination = register_token(destination, 0, destination_end) &&
                                           destination_end == destination.size();
            if (!valid_destination)
                errors.push_back(where + "instruction result must be a valid temporary register");
            uses = std::string_view(line).substr(equals + 3);
        }

        // Validate operands before publishing the result: an instruction cannot
        // read the temporary it is defining.
        for (std::size_t pos = 0; pos < uses.size();) {
            std::size_t end = pos;
            if (register_token(uses, pos, end)) {
                const auto name = std::string(uses.substr(pos, end - pos));
                if (!defined_registers.contains(name))
                    errors.push_back(where + "use of undefined temporary '" + name + "'");
                pos = end;
            } else ++pos;
        }
        if (!destination.empty() && destination.rfind("%t", 0) == 0 &&
            !defined_registers.insert(destination).second)
            errors.push_back(where + "duplicate definition of '" + destination + "'");

        if (line.rfind("br ", 0) == 0) {
            const auto target = branch_target(line, 0);
            if (target.empty()) errors.push_back(where + "branch target is missing");
            else referenced_labels.insert(target);
        } else if (line.rfind("br_if ", 0) == 0) {
            const auto yes = branch_target(line, 1);
            const auto no = branch_target(line, 2);
            if (yes.empty() || no.empty()) errors.push_back(where + "conditional branch requires two targets");
            else { referenced_labels.insert(yes); referenced_labels.insert(no); }
        }
    }
    if (!saw_module) errors.push_back("IR: missing module header");
    if (!active_function.empty()) errors.push_back("IR: function '" + active_function + "' is not closed");
    for (const auto& target : referenced_labels)
        if (!labels.contains(target)) errors.push_back("IR: branch to undefined label '" + target + "'");
    return errors;
}

std::string dump_ir(const IRResult& result) {
    std::ostringstream out;
    for (const auto& instruction : result.instructions) out << instruction << '\n';
    for (const auto& error : result.errors) out << "error: " << error << '\n';
    return out.str();
}
}
