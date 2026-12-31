# Semantic Analysis — Current Front-End Subset

The semantic analyzer consumes the parser AST. It currently provides lexical scopes, duplicate declaration detection, name resolution, primitive expression typing, function signature predeclaration, generic function inference, generic struct type validation, positional struct construction and field access.

## Primitive types

The implemented primitive set is:
- `i64`: integer literals
- `f64`: floating literals
- `string`: string literals
- `bool`: boolean literals
- `void`: no return value

This is not the final primitive type set. Unsigned integers, additional widths, `f32`, `char`, tuples and other built-in types remain future work.

The built-in `print` function accepts any number of arguments and returns void. It is a compiler-recognized intrinsic placeholder; its runtime implementation is not yet present.

## Generic functions

Function declarations may contain type parameters. The checker supports inferred and explicit type arguments, nested generic type-pattern unification, consistent inference across multiple parameters, argument-count checks, return-type substitution and diagnostics for uninferred parameters.

## Generic structs and member access

Struct declarations register user-defined type constructors and typed fields. The checker validates generic parameter references, unknown field types, constructor arity, duplicate fields, and forward/recursive type references.

Struct construction currently uses positional arguments in declaration order. Type arguments may be inferred from constructor arguments or supplied explicitly. Member access resolves the field type by substituting the concrete generic arguments.

## Marker traits and generic bounds

The front end parses marker trait declarations, exact `impl Trait for Type` registrations, and generic function bounds such as `T: Numeric + Copy`. Generic calls are checked against the inferred or explicit type argument. Bounds can be forwarded through a generic function when its type parameter carries the required bound. Trait declarations currently have no method signatures, and impl blocks do not provide method dispatch.

The AIR prototype emits a `getfield` instruction for member access and a named call for a struct constructor. These are intermediate instructions only; they do not imply executable runtime support.

## Assignment and control-flow checks

- `let` bindings are immutable; `var` bindings are mutable.
- Assignment checks target existence, mutability and type equality.
- Conditions must be bool.
- Return is rejected outside functions and checked against the declared result type.
- Duplicate declarations and unknown identifiers are diagnosed.

## Deliberate limitations

This is still an early, string-backed semantic checker, not a mature type system. It does not yet implement trait methods, associated types, blanket implementations/coherence, generic methods, enums, methods, named/default field initialization, type aliases, const generics, lifetimes, ownership/borrowing, definite assignment, flow-sensitive inference, implicit numeric promotion, a complete conversion model, or monomorphization.

The current AIR lowerer does not specialize generic functions. No native backend or executable generic runtime exists. Performance cannot be inferred from successful semantic checking.

## Implementation map

- AST and parser: `src/ast.hpp`, `src/parser.hpp`, `src/parser.cpp`.
- Type constructor metadata, inference and diagnostics: `src/semantic.hpp`, `src/semantic.cpp`.
- Initial AIR lowering: `src/ir.cpp`.
- Regression coverage: `tests/parser_test.cpp`, `tests/semantic_test.cpp`, and the `generic_frontend_smoke` / `generic_ir_smoke` CMake tests.
