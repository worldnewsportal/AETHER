#include "lexer.hpp"
#include "parser.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
namespace {
void require(bool condition,const char* message){if(!condition){std::cerr<<"FAIL: "<<message<<'\n';std::exit(1);}}
aether::ParseResult parse_source(std::string source){auto lexed=aether::Lexer(std::move(source)).scan();require(lexed.errors.empty(),"test source must lex successfully");return aether::Parser(std::move(lexed.tokens)).parse();}
}
int main(){
    auto ordinary=parse_source("fn add(a: i64, b: i64) -> i64:\n    return a + b\n");
    require(ordinary.errors.empty(),"ordinary function still parses");
    require(ordinary.module->children[0]->children.size()==3,"ordinary function AST remains compatible");
    auto generic=parse_source("fn identity<T>(value: T) -> T:\n    return value\n");
    require(generic.errors.empty(),"generic function parses");
    const auto& fn=*generic.module->children[0];
    require(fn.children.size()==3,"generic parameter, value parameter and body are retained");
    require(fn.children[0]->kind==aether::NodeKind::TypeParameter&&fn.children[0]->value=="T","generic type parameter is represented in AST");
    require(fn.children[1]->value=="value:T","generic parameter annotation is retained");
    auto nested=parse_source("fn first<T>(items: Array<T>) -> T:\n    return 1\n");
    require(nested.errors.empty(),"nested generic type annotation parses");
    require(nested.module->children[0]->children[0]->value=="T","generic declaration retained");
    require(nested.module->children[0]->children[1]->value=="items:Array<T>","nested generic type retained");
    auto explicit_call=parse_source("fn identity<T>(value: T) -> T:\n    return value\nfn main():\n    identity<Array<i64>>(1)\n");
    require(explicit_call.errors.empty(),"explicit nested generic call parses");
    const auto& call=*explicit_call.module->children[1]->children[0]->children[0]->children[0];
    require(call.kind==aether::NodeKind::CallExpr,"explicit generic invocation is a call expression");
    require(call.children.size()==3&&call.children[1]->kind==aether::NodeKind::TypeArgument,"explicit type argument is represented in the AST");
    require(call.children[1]->value=="Array<i64>","nested explicit type argument is retained");
    auto structure=parse_source("struct Box<T>:\n    value: T\n");
    require(structure.errors.empty(),"generic struct declaration parses");
    require(structure.module->children[0]->kind==aether::NodeKind::StructDecl,"struct declaration has a dedicated AST node");
    require(structure.module->children[0]->children.size()==2,"generic struct retains its type parameter and field");
    require(structure.module->children[0]->children[1]->kind==aether::NodeKind::FieldDecl,"struct field has a dedicated AST node");
    auto member_access=parse_source("fn main():\n    let value: i64 = box.value\n");
    require(member_access.errors.empty(),"member access parses");
    const auto& member=*member_access.module->children[0]->children[0]->children[0]->children[0];
    require(member.kind==aether::NodeKind::MemberExpr&&member.value=="value","member access is represented in AST");
    auto traits=parse_source("trait Numeric:\n    pass\nimpl Numeric for i64:\n    pass\nfn identity<T: Numeric + Copy>(value: T) -> T:\n    return value\n");
    require(traits.errors.empty(),"trait declarations, impl blocks and generic bounds parse");
    const auto& bounded=*traits.module->children[2];
    require(bounded.children[0]->value=="T:Numeric+Copy","multiple generic trait bounds are retained");
    auto malformed=parse_source("fn broken<T(value: T):\n    return value\n");
    require(!malformed.errors.empty(),"malformed generic parameter list is diagnosed");
    std::cout<<"AETHER parser tests: OK\n";return 0;
}
