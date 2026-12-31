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
    Error, Void, Bool, I64, F64, String, Function, TypeParameter, Applied
};

struct Type {
    TypeKind kind{TypeKind::Error};
    // Function parameter types, or arguments of an applied generic type.
    std::vector<TypeId> parameters;
    TypeId result{};
    // TypeParameter: source-level parameter name plus declaration identity.
    // Applied: generic type constructor name (for example, "Array").
    std::string name;
    std::uint32_t owner{0};
    std::uint32_t index{0};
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

    // owner identifies the generic declaration; index identifies the parameter
    // within it. This prevents same-spelled parameters in different declarations
    // from accidentally becoming the same type.
    TypeId type_parameter(const std::string& name, std::uint32_t owner,
                          std::uint32_t index);

    // Represents an application such as Array<i64> or Map<string, i64>.
    // This interns type identity only; declaration checking and substitution
    // are deliberately handled by later semantic/type-checking layers.
    TypeId applied_type(const std::string& constructor,
                        const std::vector<TypeId>& arguments);

    bool valid(TypeId id) const noexcept;
    const Type* get(TypeId id) const noexcept;
    bool is_numeric(TypeId id) const noexcept;
    std::string name(TypeId id) const;
    std::size_t size() const noexcept { return types_.size(); }

private:
    std::vector<Type> types_;
    std::unordered_map<std::string, TypeId> function_types_;
    std::unordered_map<std::string, TypeId> type_parameters_;
    std::unordered_map<std::string, TypeId> applied_types_;
    TypeId error_{};
    TypeId void_{};
    TypeId bool_{};
    TypeId i64_{};
    TypeId f64_{};
    TypeId string_{};

    TypeId add(Type type);
    static std::string function_key(const std::vector<TypeId>& parameters, TypeId result);
    static std::string applied_key(const std::string& constructor,
                                   const std::vector<TypeId>& arguments);
};

}
