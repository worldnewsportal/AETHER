# Parser and AST

## Scope

The current parser is an initial syntax frontend. It consumes the token stream produced by the AETHER lexer and creates an owned AST. It does not execute code, infer types, resolve symbols, or emit machine code.

## Implemented syntax

- `let` and `var` bindings with optional named type annotations.
- Function declarations with typed parameters and optional return type annotations.
- `return` statements.
- `if` with optional `else`.
- `while` loops.
- Expression statements.
- Integer, float, string and boolean literals.
- Identifiers, unary `-` and `not`, arithmetic, comparisons, equality, `and`, `or`, and function-call expressions.
- Indentation-delimited suites.

## AST representation

Each node stores a node kind, a compact textual value, a source location, and owned child nodes. Ownership uses `std::unique_ptr`; the AST has no references into the lexer's token storage.

## CLI

```sh
aether parse examples/hello.ae
```

The command prints a readable tree. Diagnostics include line and column.

## Known limitations

- The grammar is still a subset; classes, structs, enums, imports, `for`, collection literals and member access are not parsed yet.
- Type annotations are recorded as names only; no type checker exists yet.
- Error recovery is basic and needs malformed-input tests.
- This stage is a parser, not a complete compiler.
