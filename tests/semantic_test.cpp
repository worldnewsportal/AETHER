#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
namespace {
void require(bool ok,const char* message){if(!ok){std::cerr<<"FAIL: "<<message<<'\n';std::exit(1);}}
aether::SemanticResult check(std::string source){
 auto lexed=aether::Lexer(std::move(source)).scan();require(lexed.errors.empty(),"source lexes");
 auto parsed=aether::Parser(std::move(lexed.tokens)).parse();require(parsed.errors.empty(),"source parses");
 return aether::SemanticAnalyzer{}.analyze(*parsed.module);
}
bool contains(const std::vector<std::string>& errors,const std::string& needle){
 for(const auto& e:errors)if(e.find(needle)!=std::string::npos)return true;
 return false;
}
}
int main(){
 auto valid=check("fn main():\n    var count: i64 = 1\n    count = count + 1\n    let fixed: i64 = 4\n    print(count)\n");
 require(valid.errors.empty(),"mutable variable assignment is accepted");
 auto immutable=check("fn main():\n    let fixed: i64 = 4\n    fixed = 5\n");
 require(contains(immutable.errors,"immutable binding: fixed"),"let binding cannot be reassigned");
 auto unknown=check("fn main():\n    missing = 3\n");
 require(contains(unknown.errors,"unknown name: missing"),"unknown assignment target is rejected");
 auto mismatch=check("fn main():\n    var count: i64 = 1\n    count = 2.5\n");
 require(contains(mismatch.errors,"assignment type mismatch"),"assignment type mismatch is rejected");
 auto top_level_return=check("return\\n");
 require(contains(top_level_return.errors,"return is only valid inside a function"),"return outside a function is rejected");
 std::cout<<"AETHER semantic tests: OK\n";return 0;
}
