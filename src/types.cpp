#include "types.hpp"

#include <sstream>
#include <utility>

namespace aether {

TypeId TypeContext::add(Type type) {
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

TypeId TypeContext::function_type(const std::vector<TypeId>& parameters, TypeId result) {
    if (!valid(result)) return error_;
    for (const auto parameter : parameters)
        if (!valid(parameter)) return error_;

    for (std::size_t i = 0; i < types_.size(); ++i) {
        const auto& candidate = types_[i];
        if (candidate.kind == TypeKind::Function &&
            candidate.result == result && candidate.parameters == parameters)
            return TypeId{static_cast<std::uint32_t>(i)};
    }
    return add(Type{TypeKind::Function, parameters, result});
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
