#include <jni.h>
#include <string>
#include <utility>
#include "ir.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"
extern "C" JNIEXPORT jstring JNICALL Java_com_aether_studio_MainActivity_nativeProcess(JNIEnv* env,jobject,jstring source_input,jstring command_input) {
 const char* s=env->GetStringUTFChars(source_input,nullptr); const char* c=env->GetStringUTFChars(command_input,nullptr);
 if(!s||!c)return nullptr; std::string source(s),command(c); env->ReleaseStringUTFChars(source_input,s);env->ReleaseStringUTFChars(command_input,c);
 aether::Lexer lexer(std::move(source));auto lexed=lexer.scan();std::string out;
 for(const auto& e:lexed.errors)out+="LEX ERROR: "+e+"\n";if(!lexed.errors.empty())return env->NewStringUTF(out.c_str());
 if(command=="lex"){for(const auto& t:lexed.tokens)out+=std::to_string(t.location.line)+":"+std::to_string(t.location.column)+"  "+std::string(aether::token_name(t.kind))+"  "+t.lexeme+"\n";return env->NewStringUTF(out.c_str());}
 aether::Parser parser(std::move(lexed.tokens));auto parsed=parser.parse();
 for(const auto& e:parsed.errors)out+="PARSE ERROR: "+e+"\n";if(!parsed.errors.empty())return env->NewStringUTF(out.c_str());
 if(command=="parse")return env->NewStringUTF(aether::dump_ast(*parsed.module).c_str());
 aether::SemanticAnalyzer analyzer;auto checked=analyzer.analyze(*parsed.module);
 for(const auto& e:checked.errors)out+="SEMANTIC ERROR: "+e+"\n";if(!checked.errors.empty())return env->NewStringUTF(out.c_str());
 if(command=="check")return env->NewStringUTF("AETHER semantic check: OK\n");
 aether::IRLowerer lowerer;auto ir=lowerer.lower(*parsed.module);out=aether::dump_ir(ir);
 for(const auto& e:ir.errors)out+="IR ERROR: "+e+"\n";return env->NewStringUTF(out.c_str());
}
