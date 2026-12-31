#pragma once
#include "token.hpp"
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace aether {
enum class NodeKind {
    Module, Block, LetDecl, VarDecl, AssignStmt, Function, StructDecl, FieldDecl, TraitDecl, ImplDecl, PassStmt, TypeParameter, TypeArgument, Parameter, ReturnStmt,
    IfStmt, WhileStmt, ExprStmt, Identifier, Integer, Float, String, Boolean,
    UnaryExpr, BinaryExpr, CallExpr, MemberExpr
};
struct Node {
    NodeKind kind;
    std::string value;
    SourceLocation location;
    std::vector<std::unique_ptr<Node>> children;
    Node(NodeKind k, std::string v, SourceLocation p) : kind(k), value(std::move(v)), location(p) {}
};
const char* node_name(NodeKind kind);
}
