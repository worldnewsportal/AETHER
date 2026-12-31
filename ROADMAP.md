# AETHER Roadmap

Status labels: **Done** means implemented and tested in this repository; **Planned** means not implemented.

## M0 — Project and language foundation
- [x] Repository structure and contribution baseline
- [x] Initial syntax and semantics specification
- [x] C++23 bootstrap build
- [x] Initial lexer with source locations and indentation tokens
- [ ] Lexer unit-test suite and fuzz tests

## M1 — Parser and syntax tree
- [ ] Recursive-descent parser
- [ ] AST node model
- [ ] Indentation-based suites
- [ ] Parser diagnostics and recovery
- [ ] Golden parser tests

## M2 — Semantic analysis
- [ ] Symbol tables and lexical scopes
- [ ] Static type system and inference
- [ ] Function and module checking
- [ ] Definite assignment and control-flow checks

## M3 — Custom intermediate representation
- [ ] Typed AETHER IR
- [ ] IR verifier
- [ ] Control-flow graph
- [ ] SSA conversion
- [ ] Optimization passes

## M4 — Execution and native compilation
- [ ] Custom bytecode format and VM
- [ ] Runtime ABI specification
- [ ] AArch64 machine-code backend
- [ ] x86-64 machine-code backend
- [ ] Object writer and linker strategy

## M5 — Language maturity
- [ ] Generics, traits/interfaces, enums and structs
- [ ] Ownership and borrowing model
- [ ] Async/concurrency model
- [ ] Standard library and package manager
- [ ] Debugger, formatter and language server

## M6 — Self-hosting and platforms
- [ ] Implement compiler components in AETHER
- [ ] Bootstrap compiler written in AETHER
- [ ] Reproducible self-hosted compiler builds
- [ ] WebAssembly target
- [ ] Android, iOS, Windows, Linux and macOS SDKs

No milestone is considered complete without automated tests, documentation, and reproducible build instructions.
