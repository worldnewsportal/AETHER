#pragma once

#include "types.hpp"

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace aether {

struct HirValueId {
    std::uint32_t value{std::numeric_limits<std::uint32_t>::max()};
    friend constexpr bool operator==(HirValueId, HirValueId) = default;
};

enum class HirOpcode : std::uint8_t {
    IntegerConstant,
    FloatConstant,
    BooleanConstant,
    Add,
    Subtract,
    Multiply,
    Divide,
    CompareEqual,
    CompareLess,
    Return
};

struct HirInstruction {
    HirOpcode opcode{HirOpcode::Return};
    HirValueId result{};
    TypeId type{};
    std::vector<HirValueId> operands;
    std::string literal;
};

struct HirFunction {
    std::string name;
    TypeId function_type{};
    std::vector<HirInstruction> instructions;
};

// HIR is typed and uses compact value IDs. This first verifier intentionally
// covers straight-line functions; control-flow blocks and dominance arrive
// with the CFG/SSA milestone.
struct HirVerificationResult {
    std::vector<std::string> errors;
    bool valid() const noexcept { return errors.empty(); }
};

HirVerificationResult verify_hir(const HirFunction& function,
                                 const TypeContext& types);

}
