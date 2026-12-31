#include "lexer.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>

int main(int argc,char** argv){
    if(argc!=3||std::string(argv[1])!="lex"){
        std::cerr<<"AETHER bootstrap compiler\nUsage: aether lex <source.ae>\n";
        return 2;
    }
    std::ifstream file(argv[2],std::ios::binary);
    if(!file){std::cerr<<"error: cannot open source file: "<<argv[2]<<"\n";return 2;}
    std::string source((std::istreambuf_iterator<char>(file)),{});
    aether::Lexer lexer(std::move(source));
    auto result=lexer.scan();
    for(const auto& token:result.tokens)
        std::cout<<token.location.line<<":"<<token.location.column<<"  "<<aether::token_name(token.kind)<<"  "<<token.lexeme<<"\n";
    for(const auto& error:result.errors)std::cerr<<"error: "<<error<<"\n";
    return result.errors.empty()?0:1;
}
