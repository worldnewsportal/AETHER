#include "hir.hpp"

#include <cstdlib>
#include <iostream>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
}

int main() {
    aether::TypeContext types;
    const auto signature = types.function_type({types.i64_type()}, types.i64_type());

    aether::HirFunction valid{"sum", signature, {
        {aether::HirOpcode::IntegerConstant, {0}, types.i64_type(), {}, "20"},
        {aether::HirOpcode::IntegerConstant, {1}, types.i64_type(), {}, "22"},
        {aether::HirOpcode::Add, {2}, types.i64_type(), {{0}, {1}}, {}},
        {aether::HirOpcode::Return, {}, types.i64_type(), {{2}}, {}}
    }};
    require(aether::verify_hir(valid, types).valid(),
            "well-typed straight-line function is accepted");

    auto wrong_type = valid;
    wrong_type.instructions[2].type = types.f64_type();
    require(!aether::verify_hir(wrong_type, types).valid(),
            "mixed arithmetic types are rejected");

    auto duplicate = valid;
    duplicate.instructions[1].result = {0};
    require(!aether::verify_hir(duplicate, types).valid(),
            "duplicate value definitions are rejected");

    auto wrong_return_type = valid;
    wrong_return_type.instructions.back().type = types.f64_type();
    require(!aether::verify_hir(wrong_return_type, types).valid(),
            "return instruction type must match function signature");

    auto extra_arithmetic_operand = valid;
    extra_arithmetic_operand.instructions[2].operands.push_back({0});
    require(!aether::verify_hir(extra_arithmetic_operand, types).valid(),
            "arithmetic instructions reject extra operands");

    auto extra_comparison_operand = valid;
    extra_comparison_operand.function_type =
        types.function_type({types.i64_type()}, types.bool_type());
    extra_comparison_operand.instructions[2] = {
        aether::HirOpcode::CompareEqual, {2}, types.bool_type(), {{0}, {1}, {0}}, {}
    };
    extra_comparison_operand.instructions.back().type = types.bool_type();
    require(!aether::verify_hir(extra_comparison_operand, types).valid(),
            "comparison instructions reject extra operands");

    auto missing_return = valid;
    missing_return.instructions.pop_back();
    require(!aether::verify_hir(missing_return, types).valid(),
            "missing return is rejected");

    auto after_return = valid;
    after_return.instructions.push_back(
        {aether::HirOpcode::IntegerConstant, {3}, types.i64_type(), {}, "1"});
    require(!aether::verify_hir(after_return, types).valid(),
            "instructions after return are rejected");

    std::cout << "AETHER HIR tests: OK\n";
    return 0;
}
