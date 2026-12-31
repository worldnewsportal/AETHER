#include <jni.h>
#include <exception>
#include <string>
#include <utility>

#include "ir.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"

namespace {
jstring make_result(JNIEnv* env, const std::string& value) {
    return env->NewStringUTF(value.c_str());
}
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_aether_studio_MainActivity_nativeProcess(
    JNIEnv* env,
    jobject,
    jstring source_input,
    jstring command_input
) {
    if (source_input == nullptr || command_input == nullptr) {
        return make_result(env, "JNI ERROR: source or command was null");
    }

    const char* source_chars = env->GetStringUTFChars(source_input, nullptr);
    if (source_chars == nullptr) return nullptr;

    const char* command_chars = env->GetStringUTFChars(command_input, nullptr);
    if (command_chars == nullptr) {
        env->ReleaseStringUTFChars(source_input, source_chars);
        return nullptr;
    }

    std::string source;
    std::string command;
    try {
        source.assign(source_chars);
        command.assign(command_chars);
    } catch (...) {
        env->ReleaseStringUTFChars(source_input, source_chars);
        env->ReleaseStringUTFChars(command_input, command_chars);
        return make_result(env, "JNI ERROR: could not allocate compiler input");
    }

    env->ReleaseStringUTFChars(source_input, source_chars);
    env->ReleaseStringUTFChars(command_input, command_chars);

    try {
        aether::Lexer lexer(std::move(source));
        auto lexed = lexer.scan();
        std::string output;

        for (const auto& error : lexed.errors) output += "LEX ERROR: " + error + "\n";
        if (!lexed.errors.empty()) return make_result(env, output);

        if (command == "lex") {
            for (const auto& token : lexed.tokens) {
                output += std::to_string(token.location.line) + ":" +
                    std::to_string(token.location.column) + "  " +
                    std::string(aether::token_name(token.kind)) + "  " +
                    token.lexeme + "\n";
            }
            return make_result(env, output);
        }

        if (command != "parse" && command != "check" && command != "ir") {
            return make_result(env, "JNI ERROR: unsupported compiler command");
        }

        aether::Parser parser(std::move(lexed.tokens));
        auto parsed = parser.parse();
        for (const auto& error : parsed.errors) output += "PARSE ERROR: " + error + "\n";
        if (!parsed.errors.empty()) return make_result(env, output);

        if (command == "parse") return make_result(env, aether::dump_ast(*parsed.module));

        aether::SemanticAnalyzer analyzer;
        auto checked = analyzer.analyze(*parsed.module);
        for (const auto& error : checked.errors) output += "SEMANTIC ERROR: " + error + "\n";
        if (!checked.errors.empty()) return make_result(env, output);

        if (command == "check") return make_result(env, "AETHER semantic check: OK\n");

        aether::IRLowerer lowerer;
        auto ir = lowerer.lower(*parsed.module);
        output = aether::dump_ir(ir);
        for (const auto& error : ir.errors) output += "IR ERROR: " + error + "\n";
        return make_result(env, output);
    } catch (const std::exception& error) {
        return make_result(env, std::string("COMPILER EXCEPTION: ") + error.what());
    } catch (...) {
        return make_result(env, "COMPILER EXCEPTION: unknown native exception");
    }
}
