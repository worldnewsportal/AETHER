#include "ir.hpp"
#include <sstream>
#include <utility>

namespace aether {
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
    return {code_, errors_};
}
std::string dump_ir(const IRResult& result) {
    std::ostringstream out;
    for (const auto& instruction : result.instructions) out << instruction << '\n';
    for (const auto& error : result.errors) out << "error: " << error << '\n';
    return out.str();
}
}
