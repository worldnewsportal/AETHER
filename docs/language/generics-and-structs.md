# Generics and user-defined type constructors

**Status:** Implemented front-end subset; not a complete generic type system.

This document records the generic-language surface currently parsed and checked by the C++23 bootstrap compiler. It does not promise runtime support, native code generation, or monomorphization.

## Generic functions

A function may declare type parameters before its value parameters:

```ae
fn identity<T>(value: T) -> T:
    return value
```

The compiler records each type parameter in the function signature. Calls may infer type arguments from value arguments:

```ae
fn main():
    let number: i64 = identity(42)
    let word: string = identity("AETHER")
```

The same generic function can be checked independently with different inferred types at different call sites.

Callers may also provide type arguments explicitly:

```ae
fn main():
    let number: i64 = identity<i64>(42)
```

The current checker verifies:
- Explicit type-argument count against the function's generic parameter count.
- Inferred or explicit type arguments against the corresponding value-argument types.
- Consistency when one type parameter appears in multiple parameter positions.
- A diagnostic when a type parameter cannot be inferred and was not supplied explicitly.

Nested type patterns are structurally unified. For example, a parameter of type `Box<T>` is matched against an argument type such as `Box<i64>` when `Box` has been declared.

## Marker traits and generic bounds

The current front end supports marker traits with explicit implementations and generic bounds:

```ae
trait Numeric:
    pass

impl Numeric for i64:
    pass

fn identity<T: Numeric>(value: T) -> T:
    return value
```

Multiple bounds can be written with `+`, for example `T: Numeric + Copy`. Calls are checked against the inferred or explicit type argument. A generic function may forward a type parameter to another bounded generic function when its own bound proves the required trait. Duplicate implementations and unknown trait names are diagnosed.

This is only a marker-trait subset: traits do not yet declare callable methods, implementations do not provide method bodies or associated types, and there is no blanket implementation or coherence system. A trait implementation currently records an exact trait/type pair; it does not generate runtime dispatch.

## Generic structs

A struct can declare type parameters and typed fields:

```ae
struct Box<T>:
    value: T
```

The front end registers the struct as a type constructor. It validates field types, generic parameter use, duplicate field names, forward references between declared structs, and the number of type arguments in type references.

A generic type can be used in a function signature:

```ae
fn accept(box: Box<i64>):
    return
```

Struct values can currently be constructed positionally in declaration field order. Type arguments can be inferred from the supplied values or written explicitly:

```ae
fn main():
    let inferred: Box<i64> = Box(42)
    let explicit: Box<i64> = Box<i64>(42)
    let stored: i64 = inferred.value
```

The checker verifies constructor argument count and field types. Member access resolves a field's type after substituting the concrete struct type arguments. The initial AIR lowerer emits a `getfield` operation for member access; this is an intermediate representation operation, not executable native code.

## Currently supported primitive types

The semantic checker currently recognizes `i64`, `f64`, `bool`, `string`, and `void`. Other primitive families are design targets, not part of this implemented subset.

## Deliberate limitations

The following are **not implemented** yet:

- Methods, enums, named/default field initializers, and generic methods.
- Trait methods, associated types, blanket implementations, coherence/orphan rules, and trait-object/dynamic dispatch.
- Type aliases, higher-kinded types, const generics, variance, and lifetime parameters.
- Full type checking for every AST context and all conversion/coercion rules.
- Generic monomorphization or dictionary-based runtime dispatch.
- Native code generation and executable generic programs.

The current AIR lowerer ignores explicit type-argument metadata when lowering a call. It does not specialize generic functions. Therefore successful semantic checking is not evidence that a generic program can currently execute.

## Implementation map

- Parser and AST: `src/parser.cpp`, `src/parser.hpp`, `src/ast.hpp`.
- Function inference and type-constructor validation: `src/semantic.cpp`, `src/semantic.hpp`.
- AIR metadata handling: `src/ir.cpp`.
- Regression coverage: `tests/parser_test.cpp`, `tests/semantic_test.cpp`.

Changes to this subset must retain positive and negative tests. The next major generic milestone is a real typed HIR representation with explicit generic substitutions, followed by monomorphization after the type system and native ABI are stable.
