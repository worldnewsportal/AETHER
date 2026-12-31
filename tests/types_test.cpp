#include "types.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\\n';
        std::exit(1);
    }
}
}

int main() {
    aether::TypeContext types;

    require(types.valid(types.i64_type()), "primitive type IDs are valid");
    require(types.is_numeric(types.i64_type()), "i64 is numeric");
    require(types.is_numeric(types.f64_type()), "f64 is numeric");
    require(!types.is_numeric(types.bool_type()), "bool is not numeric");

    const auto first = types.function_type(
        {types.i64_type(), types.f64_type()}, types.bool_type());
    const auto second = types.function_type(
        {types.i64_type(), types.f64_type()}, types.bool_type());
    const auto different = types.function_type(
        {types.f64_type(), types.i64_type()}, types.bool_type());

    require(first == second, "structurally equal function types are interned");
    require(first != different, "parameter order affects function type identity");
    require(types.name(first) == "fn(i64, f64) -> bool",
            "function type has deterministic display name");

    const auto count_before = types.size();
    for (int i = 0; i < 10000; ++i) {
        const auto repeated = types.function_type(
            {types.i64_type(), types.f64_type()}, types.bool_type());
        require(repeated == first, "repeated lookup returns canonical type ID");
    }
    require(types.size() == count_before, "repeated lookup does not grow type table");

    const aether::TypeId invalid{std::numeric_limits<std::uint32_t>::max()};
    require(!types.valid(invalid), "invalid type ID is rejected");
    require(types.get(invalid) == nullptr, "invalid lookup returns null");
    require(types.function_type({invalid}, types.void_type()) == types.error(),
            "invalid parameter type produces error type");

    std::cout << "AETHER type-context tests: OK\\n";
    return 0;
}
