# AETHER Roadmap

Status: **Done** means implemented and covered by the current CI; **In progress** means implementation exists but coverage or hardening remains; **Planned** means not implemented.

## M0 — Foundation
- [x] Repository structure, initial specification and C++23 bootstrap build
- [x] Lexer with source locations and indentation tokens
- [ ] Broad lexer unit tests and fuzzing

## M1 — Parser and AST
- [x] Initial AST and recursive-descent parser
- [x] Indentation suites, declarations, functions, conditionals, loops and expressions
- [x] Parser CLI and CI smoke test
- [ ] Error recovery hardening and parser golden tests

## M2 — Semantic analysis
- [x] Lexical scopes and symbol lookup
- [x] Duplicate declaration and unknown-name diagnostics
- [x] Primitive expression typing
- [x] Function signature predeclaration and call checks
- [x] Condition and return-type checks
- [ ] Definite assignment, mutability rules and richer inference
- [ ] Comprehensive semantic positive/negative tests

## M3 — Custom intermediate representation
- [ ] Typed AETHER IR and verifier
- [ ] Control-flow graph and SSA
- [ ] Optimization passes

## M4 — Execution and native compilation
- [ ] Custom bytecode and VM
- [ ] Runtime ABI
- [ ] Native AArch64 and x86-64 code generators
- [ ] Object writer and linker strategy

## M5 — Ecosystem
- [ ] Standard library and package manager
- [ ] Debugger, formatter and language server
- [ ] Generics, user-defined types, ownership and concurrency

## M6 — Self-hosting and platforms
- [ ] Compiler implementation in AETHER
- [ ] Reproducible self-hosted bootstrap
- [ ] WebAssembly and platform SDKs

AETHER is not yet a complete compiler, native compiler, self-hosted language, or production-ready platform. A milestone is not complete until code, tests and documentation agree.
