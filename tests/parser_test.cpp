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
    auto malformed=parse_source("fn broken<T(value: T):\n    return value\n");
    require(!malformed.errors.empty(),"malformed generic parameter list is diagnosed");
    std::cout<<"AETHER parser tests: OK\n";return 0;
}
