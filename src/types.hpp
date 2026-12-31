#pragma once

#include <cstdint>
#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

namespace aether {

struct TypeId {
    std::uint32_t value{std::numeric_limits<std::uint32_t>::max()};
    friend constexpr bool operator==(TypeId, TypeId) = default;
};

enum class TypeKind : std::uint8_t {
    Error, Void, Bool, I64, F64, String, Function
};

struct Type {
    TypeKind kind{TypeKind::Error};
    std::vector<TypeId> parameters;
    TypeId result{};
};

// Canonical type interning. IDs are stable within this context; Type pointers
// returned by get() are transient and must not be retained across mutations.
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
    std::size_t size() const noexcept { return types_.size(); }

private:
    std::vector<Type> types_;
    std::unordered_map<std::string, TypeId> function_types_;
    TypeId error_{};
    TypeId void_{};
    TypeId bool_{};
    TypeId i64_{};
    TypeId f64_{};
    TypeId string_{};

    TypeId add(Type type);
    static std::string function_key(const std::vector<TypeId>& parameters, TypeId result);
};

}
