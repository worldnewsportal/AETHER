# Semantic Analysis — Initial Implementation

The semantic analyzer consumes the parser AST. It currently provides lexical scopes, duplicate declaration detection, name resolution, primitive expression typing, function signature predeclaration, call arity/type checks, boolean condition checks, and return-type checks.

## Initial primitive types

- `i64`: integer literals
- `f64`: floating literals
- `string`: string literals
- `bool`: boolean literals
- `void`: no return value

The built-in `print` function accepts any number of arguments and returns void. This is a compiler-recognized intrinsic placeholder; its runtime implementation is not yet present.

## Deliberate limitations

This is an early checker, not a mature type system. There is no implicit numeric promotion, generics, user-defined types, definite-assignment analysis, mutability enforcement for assignments, module imports, or flow-sensitive inference. Assignment statements are not part of the current grammar. Type rules must be expanded through versioned specifications and tests.
