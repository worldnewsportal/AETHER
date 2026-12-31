#include "lexer.hpp"
#include "parser.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <utility>

int main(int argc,char** argv){
    if(argc!=3){
        std::cerr<<"AETHER bootstrap compiler\\nUsage: aether <lex|parse> <source.ae>\\n";
        return 2;
    }
    const std::string command=argv[1];
    if(command!="lex"&&command!="parse"){
        std::cerr<<"error: unknown command '"<<command<<"'\\n";
        return 2;
    }
    std::ifstream file(argv[2],std::ios::binary);
    if(!file){std::cerr<<"error: cannot open source file: "<<argv[2]<<"\\n";return 2;}
    std::string source((std::istreambuf_iterator<char>(file)),{});
    aether::Lexer lexer(std::move(source));
    auto lexed=lexer.scan();
    for(const auto& error:lexed.errors)std::cerr<<"lex error: "<<error<<"\\n";
    if(!lexed.errors.empty())return 1;
    if(command=="lex"){
        for(const auto& token:lexed.tokens)
            std::cout<<token.location.line<<":"<<token.location.column<<"  "<<aether::token_name(token.kind)<<"  "<<token.lexeme<<"\\n";
        return 0;
    }
    aether::Parser parser(std::move(lexed.tokens));
    auto parsed=parser.parse();
    for(const auto& error:parsed.errors)std::cerr<<"parse error: "<<error<<"\\n";
    if(!parsed.errors.empty())return 1;
    std::cout<<aether::dump_ast(*parsed.module);
    return 0;
}
