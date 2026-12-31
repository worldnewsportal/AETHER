#include "types.hpp"

#include <sstream>
#include <stdexcept>
#include <utility>

namespace aether {

TypeId TypeContext::add(Type type) {
    if (types_.size() >= std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("AETHER type table exceeds TypeId capacity");
    const auto id = TypeId{static_cast<std::uint32_t>(types_.size())};
    types_.push_back(std::move(type));
    return id;
}

TypeContext::TypeContext() {
    error_ = add(Type{TypeKind::Error, {}, {}});
    void_ = add(Type{TypeKind::Void, {}, {}});
    bool_ = add(Type{TypeKind::Bool, {}, {}});
    i64_ = add(Type{TypeKind::I64, {}, {}});
    f64_ = add(Type{TypeKind::F64, {}, {}});
    string_ = add(Type{TypeKind::String, {}, {}});
}

bool TypeContext::valid(TypeId id) const noexcept {
    return static_cast<std::size_t>(id.value) < types_.size();
}

const Type* TypeContext::get(TypeId id) const noexcept {
    return valid(id) ? &types_[id.value] : nullptr;
}

bool TypeContext::is_numeric(TypeId id) const noexcept {
    const auto* type = get(id);
    return type != nullptr &&
        (type->kind == TypeKind::I64 || type->kind == TypeKind::F64);
}

std::string TypeContext::function_key(const std::vector<TypeId>& parameters, TypeId result) {
    std::string key;
    key.reserve(16 + parameters.size() * 12);
    key += std::to_string(result.value);
    key.push_back(':');
    for (const auto parameter : parameters) {
        key += std::to_string(parameter.value);
        key.push_back(',');
    }
    return key;
}

TypeId TypeContext::function_type(const std::vector<TypeId>& parameters, TypeId result) {
    if (!valid(result)) return error_;
    for (const auto parameter : parameters)
        if (!valid(parameter)) return error_;

    auto key = function_key(parameters, result);
    if (const auto found = function_types_.find(key); found != function_types_.end())
        return found->second;

    const auto id = add(Type{TypeKind::Function, parameters, result});
    function_types_.emplace(std::move(key), id);
    return id;
}

std::string TypeContext::name(TypeId id) const {
    const auto* type = get(id);
    if (type == nullptr) return "<invalid-type>";
    switch (type->kind) {
    case TypeKind::Error: return "<error>";
    case TypeKind::Void: return "void";
    case TypeKind::Bool: return "bool";
    case TypeKind::I64: return "i64";
    case TypeKind::F64: return "f64";
    case TypeKind::String: return "string";
    case TypeKind::Function: {
        std::ostringstream out;
        out << "fn(";
        for (std::size_t i = 0; i < type->parameters.size(); ++i) {
            if (i != 0) out << ", ";
            out << name(type->parameters[i]);
        }
        out << ") -> " << name(type->result);
        return out.str();
    }
    }
    return "<invalid-type>";
}

}
