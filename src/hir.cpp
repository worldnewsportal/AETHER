#include "hir.hpp"

#include <string>
#include <unordered_map>

namespace aether {
namespace {
void fail(HirVerificationResult& result, const std::string& message) {
    result.errors.push_back(message);
}
}

HirVerificationResult verify_hir(const HirFunction& function,
                                 const TypeContext& types) {
    HirVerificationResult result;
    const auto* signature = types.get(function.function_type);
    if (signature == nullptr || signature->kind != TypeKind::Function) {
        fail(result, "function has an invalid function type");
        return result;
    }

    std::unordered_map<std::uint32_t, TypeId> values;
    bool saw_return = false;
    for (std::size_t index = 0; index < function.instructions.size(); ++index) {
        const auto& instruction = function.instructions[index];
        if (saw_return) {
            fail(result, "instruction appears after return");
            break;
        }
        if (!types.valid(instruction.type)) {
            fail(result, "instruction has an invalid type");
            continue;
        }

        const auto operand_type = [&](std::size_t operand) -> TypeId {
            if (operand >= instruction.operands.size()) return types.error();
            const auto found = values.find(instruction.operands[operand].value);
            return found == values.end() ? types.error() : found->second;
        };
        const auto define = [&]() {
            if (instruction.result.value == std::numeric_limits<std::uint32_t>::max()) {
                fail(result, "value definition uses invalid ID");
                return;
            }
            if (!values.emplace(instruction.result.value, instruction.type).second)
                fail(result, "value ID is defined more than once");
        };

        switch (instruction.opcode) {
        case HirOpcode::IntegerConstant:
            if (!instruction.operands.empty() || instruction.type != types.i64_type())
                fail(result, "integer constant must produce i64 and have no operands");
            define();
            break;
        case HirOpcode::FloatConstant:
            if (!instruction.operands.empty() || instruction.type != types.f64_type())
                fail(result, "float constant must produce f64 and have no operands");
            define();
            break;
        case HirOpcode::BooleanConstant:
            if (!instruction.operands.empty() || instruction.type != types.bool_type())
                fail(result, "boolean constant must produce bool and have no operands");
            define();
            break;
        case HirOpcode::Add:
        case HirOpcode::Subtract:
        case HirOpcode::Multiply:
        case HirOpcode::Divide: {
            if (instruction.operands.size() != 2)
                fail(result, "arithmetic instruction requires exactly two operands");
            const auto left = operand_type(0);
            const auto right = operand_type(1);
            if (left != instruction.type || right != instruction.type ||
                !types.is_numeric(instruction.type))
                fail(result, "arithmetic operand and result types must match and be numeric");
            define();
            break;
        }
        case HirOpcode::CompareEqual:
        case HirOpcode::CompareLess: {
            if (instruction.operands.size() != 2)
                fail(result, "comparison instruction requires exactly two operands");
            if (instruction.type != types.bool_type())
                fail(result, "comparison result must be bool");
            const auto left = operand_type(0);
            const auto right = operand_type(1);
            if (left == types.error() || right != left)
                fail(result, "comparison operands must be defined and have matching types");
            define();
            break;
        }
        case HirOpcode::Return: {
            if (instruction.operands.size() > 1)
                fail(result, "return accepts at most one operand");
            if (instruction.type != signature->result)
                fail(result, "return instruction type does not match function result type");
            const auto expected = signature->result;
            const auto actual = instruction.operands.empty()
                ? types.void_type() : operand_type(0);
            if (actual == types.error() || actual != expected)
                fail(result, "return value does not match function result type");
            saw_return = true;
            break;
        }
        }
    }

    if (!saw_return) fail(result, "function has no return instruction");
    return result;
}

}
