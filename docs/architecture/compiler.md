# Compiler Architecture

## Current implementation

The repository currently contains a C++23 bootstrap lexer and command-line entry point. It is intentionally small and does not claim to be a complete compiler.

## Intended pipeline

1. Source manager: file loading, source buffers and locations.
2. Lexer: deterministic tokenization and indentation handling.
3. Parser: recursive-descent parser producing an owned AST.
4. Semantic analysis: scopes, name resolution and static types.
5. AETHER IR: typed, target-independent intermediate representation.
6. Optimizer: verified transformation passes.
7. Backends: custom AArch64 and x86-64 code generators, plus a separately specified portable bytecode target.
8. Link stage: object format and platform ABI integration.

## Independence constraints

- Do not use LLVM, GCC, Clang, transpilers or another language compiler as AETHER's code generator.
- C++23 is currently used only to implement bootstrap tools.
- Do not emit JavaScript or C as an intermediate representation for AETHER programs.
- The compiler must eventually compile its own implementation written in AETHER.
- Platform system libraries and documented ABI interfaces remain legitimate OS integration boundaries.

## Backend strategy

Implement a small, verifiable instruction selector and register allocator per architecture. Use architecture manuals and ABI specifications as references. Do not claim a target is supported until generated binaries pass execution tests on that target.
