#pragma once

#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace aether {

struct TypeId {
    std::uint32_t value{std::numeric_limits<std::uint32_t>::max()};
    friend constexpr bool operator==(TypeId, TypeId) = default;
};

enum class TypeKind : std::uint8_t {
    Error,
    Void,
    Bool,
    I64,
    F64,
    String,
    Function
};

struct Type {
    TypeKind kind{TypeKind::Error};
    std::vector<TypeId> parameters;
    TypeId result{};
};

// Canonical type interning for the compiler front end. Equal structural types
// receive the same TypeId within one context. TypeIds are context-local.
class TypeContext {
public:
    TypeContext();

    TypeId error() const noexcept { return error_; }
    TypeId void_type() const noexcept { return void_; }
    TypeId bool_type() const noexcept { return bool_; }
    TypeId i64_type() const noexcept { return i64_; }
    TypeId f64_type() const noexcept { return f64_; }
    TypeId string_type() const noexcept { return string_; }

    TypeId function_type(const std::vector<TypeId>& parameters, TypeId result);
    bool valid(TypeId id) const noexcept;
    const Type* get(TypeId id) const noexcept;
    bool is_numeric(TypeId id) const noexcept;
    std::string name(TypeId id) const;

private:
    std::vector<Type> types_;
    TypeId error_{};
    TypeId void_{};
    TypeId bool_{};
    TypeId i64_{};
    TypeId f64_{};
    TypeId string_{};

    TypeId add(Type type);
};

}
