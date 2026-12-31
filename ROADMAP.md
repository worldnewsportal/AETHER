# AETHER Roadmap

Status labels: **Done** means implemented and tested in this repository; **In progress** means code exists but acceptance tests are pending; **Planned** means not implemented.

## M0 — Project and language foundation
- [x] Repository structure and contribution baseline
- [x] Initial syntax and semantics specification
- [x] C++23 bootstrap build configuration
- [x] Initial lexer with source locations and indentation tokens
- [ ] Comprehensive lexer unit tests and fuzz tests

## M1 — Parser and syntax tree
- [x] Initial AST node model
- [x] Recursive-descent parser for initial statements and expressions
- [x] Indentation-based suites
- [x] Parser diagnostics
- [ ] Parser error recovery hardening
- [ ] Golden parser tests and malformed-input tests
- [ ] Confirm latest GitHub Actions run is green

## M2 — Semantic analysis
- [ ] Symbol tables and lexical scopes
- [ ] Name resolution
- [ ] Static type system and type inference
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

No milestone is considered complete without automated tests, documentation, and reproducible build instructions. Native code generation and self-hosting are not implemented yet.
