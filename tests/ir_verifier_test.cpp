#include "ir.hpp"
#include <cassert>
#include <string>
#include <vector>

int main() {
    const std::vector<std::string> valid{
        "module @aether",
        "func.begin @main",
        "%t0 = const.i64 7",
        "%t1 = const.i64 3",
        "%t2 = add %t0, %t1",
        "br_if %t2, Lyes, Lno",
        "Lyes:",
        "ret %t2",
        "Lno:",
        "ret",
        "func.end @main"
    };
    assert(aether::verify_ir(valid).empty());

    const auto undefined_register = aether::verify_ir({
        "module @aether", "%t1 = neg %t0"
    });
    assert(!undefined_register.empty());

    const auto undefined_label = aether::verify_ir({
        "module @aether", "br Lmissing"
    });
    assert(!undefined_label.empty());

    const auto self_use = aether::verify_ir({
        "module @aether", "%t0 = neg %t0"
    });
    assert(!self_use.empty());

    const auto duplicate_label = aether::verify_ir({
        "module @aether", "L0:", "L0:"
    });
    assert(!duplicate_label.empty());

    const auto duplicate_register = aether::verify_ir({
        "module @aether", "%t0 = const.i64 1", "%t0 = const.i64 2"
    });
    assert(!duplicate_register.empty());

    const auto mismatched_function = aether::verify_ir({
        "module @aether", "func.begin @first", "func.end @second"
    });
    assert(!mismatched_function.empty());

    const std::vector<std::string> typed_valid{
        "module @aether",
        "%t0 = const.i64 9",
        "%t1 = const.i64 4",
        "%t2 = sub.i64 %t0, %t1",
        "%t3 = cmp.gt.i64 %t2, %t1",
        "%t4 = not.bool %t3",
        "Ldone:",
        "br_if %t4, Ldone, Ldone"
    };
    assert(aether::verify_typed_ir(typed_valid).empty());

    const auto mixed_arithmetic = aether::verify_typed_ir({
        "module @aether",
        "%t0 = const.i64 1",
        "%t1 = const.f64 2.0",
        "%t2 = add.i64 %t0, %t1"
    });
    assert(!mixed_arithmetic.empty());

    const auto non_boolean_branch = aether::verify_typed_ir({
        "module @aether",
        "%t0 = const.i64 1",
        "Lyes:",
        "Lno:",
        "br_if %t0, Lyes, Lno"
    });
    assert(!non_boolean_branch.empty());

    const auto untyped_arithmetic = aether::verify_typed_ir({
        "module @aether",
        "%t0 = const.i64 1",
        "%t1 = add %t0, %t0"
    });
    assert(!untyped_arithmetic.empty());
}
