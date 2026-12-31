#include "types.hpp"

#include <cstdlib>
#include <iostream>
#include <limits>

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

    const auto t0 = types.type_parameter("T", 41, 0);
    const auto t0_again = types.type_parameter("T", 41, 0);
    const auto u0 = types.type_parameter("T", 42, 0);
    const auto t1 = types.type_parameter("U", 41, 1);
    require(t0 == t0_again, "generic parameter identity is interned per declaration/index");
    require(t0 != u0, "same parameter spelling in different declarations has distinct identity");
    require(t0 != t1, "different generic parameter indices have distinct identity");
    require(types.name(t0) == "T", "generic parameter preserves source-level name");

    const auto array_i64 = types.applied_type("Array", {types.i64_type()});
    const auto array_i64_again = types.applied_type("Array", {types.i64_type()});
    const auto array_f64 = types.applied_type("Array", {types.f64_type()});
    const auto map_type = types.applied_type("Map", {types.string_type(), types.i64_type()});
    require(array_i64 == array_i64_again, "equal applied generic types are interned");
    require(array_i64 != array_f64, "different generic arguments have distinct identity");
    require(array_i64 != map_type, "different generic constructors have distinct identity");
    require(types.name(array_i64) == "Array<i64>", "applied generic type has readable name");
    require(types.name(map_type) == "Map<string, i64>", "multi-argument generic type is printable");
    require(types.applied_type("", {types.i64_type()}) == types.error(),
            "empty generic constructor is rejected");
    require(types.applied_type("Array", {}) == types.error(),
            "generic application without arguments is rejected");

    const aether::TypeId invalid{std::numeric_limits<std::uint32_t>::max()};
    require(!types.valid(invalid), "invalid type ID is rejected");
    require(types.get(invalid) == nullptr, "invalid lookup returns null");
    require(types.function_type({invalid}, types.void_type()) == types.error(),
            "invalid parameter type produces error type");
    require(types.applied_type("Array", {invalid}) == types.error(),
            "invalid generic argument produces error type");

    std::cout << "AETHER type-context tests: OK\n";
    return 0;
}
