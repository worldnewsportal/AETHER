# AETHER Language Specification — Draft 0002: Generics, Structs and Marker Traits

**Status:** Draft; the syntax and checks listed as implemented are covered by the bootstrap compiler's CI. This specification does not define native execution or a stable ABI.

This document extends Draft 0001. It specifies the implemented front-end subset and explicitly separates it from future generic-language features.

## 1. Generic functions

A function may declare type parameters before its value parameters:

```ae
fn identity<T>(value: T) -> T:
    return value
```

A type parameter may have one or more marker-trait bounds:

```ae
fn bounded<T: Numeric + Copy>(value: T) -> T:
    return value
```

Bounds are separated by `+`. The current checker validates that each named trait exists and that every inferred or explicit concrete type argument has a matching registered implementation.

Call-site type arguments may be inferred:

```ae
identity(42)
```

or supplied explicitly:

```ae
identity<i64>(42)
```

Inference structurally matches nested type patterns and rejects conflicting inferences for the same type parameter. A generic parameter that cannot be inferred must be supplied explicitly.

## 2. Struct declarations and values

A struct may declare type parameters and typed fields:

```ae
struct Box<T>:
    value: T
```

Struct values use positional construction in declaration field order:

```ae
let box: Box<i64> = Box(42)
let explicit: Box<i64> = Box<i64>(42)
let value: i64 = box.value
```

The current front end checks constructor arity, field argument types, type-constructor arity, and member existence/type. Generic substitutions are applied when resolving a field's type. Forward and recursive type references are supported.

Named field initializers, default values, methods, enums and generic struct bounds are not defined by this implemented subset.

## 3. Marker traits and implementations

A marker trait is declared with an indented body:

```ae
trait Numeric:
    pass
```

A type registers an implementation explicitly:

```ae
impl Numeric for i64:
    pass
```

The current implementation model is an exact trait/type registration. Duplicate trait declarations, duplicate implementations, unknown traits and unsatisfied generic bounds are diagnosed. Bounds may be forwarded through a generic function when its type parameter carries the required bound.

Marker traits currently have no method signatures. An `impl` block does not yet provide methods, associated types, or dynamic dispatch. There are no blanket implementations or full coherence/orphan rules.

## 4. Current primitive type subset

The semantic checker currently recognizes `i64`, `f64`, `bool`, `string`, and `void`. Other integer widths, unsigned types, `f32`, `char`, and additional built-in types remain future work.

## 5. Compiler and execution boundary

The current semantic analyzer checks these constructs, and the textual AIR prototype can represent struct construction calls and member access. The AIR lowerer does not monomorphize generic functions or generate specialized machine code. No native backend or executable generic runtime is implemented.

Successful parsing and semantic checking therefore do not imply that the source program can execute.

## 6. Future extensions

Future specifications must define, before implementation:
- Trait methods, associated types, default methods and implementation coherence.
- Generic methods, generic bounds on structs, and generic implementations.
- Named/default struct field initialization, enums and pattern matching.
- Monomorphization or an alternative dispatch model.
- Interaction with ownership, borrowing, lifetimes and concurrency.
- Full type identity, conversion/coercion rules and ABI representation.

## 7. Implementation and tests

Implementation: `src/ast.hpp`, `src/token.hpp`, `src/lexer.cpp`, `src/parser.cpp`, `src/semantic.hpp`, `src/semantic.cpp`, and `src/ir.cpp`.

Regression coverage: `tests/parser_test.cpp`, `tests/semantic_test.cpp`, and the `generic_frontend_smoke` / `generic_ir_smoke` CMake tests.
