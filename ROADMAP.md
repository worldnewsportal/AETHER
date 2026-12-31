# AETHER Roadmap

Status: **Done** means implemented and covered by the current CI; **In progress** means implementation exists but coverage or hardening remains; **Planned** means not implemented.

The project's independence boundaries and allowed external infrastructure are defined in [Toolchain Independence Policy](docs/architecture/toolchain-independence.md). Performance requirements are defined in [Performance Architecture](docs/architecture/performance.md).

## M0 — Foundation
- [x] Repository structure, initial specification and C++23 bootstrap build
- [x] Lexer with source locations and indentation tokens
- [x] Initial lexer unit tests
- [ ] Lexer fuzzing and broad edge-case coverage

## M1 — Parser and AST
- [x] Initial AST and recursive-descent parser
- [x] Indentation suites, declarations, functions, conditionals, loops and expressions
- [x] Parser CLI and CI smoke test
- [x] Initial parser unit tests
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
- [x] Initial textual AIR lowering prototype
- [x] Structural verifier for register definitions/uses, labels and function boundaries
- [x] Typed-instruction verification foundation for primitive operations and boolean branches
- [ ] End-to-end typed AIR lowering (typed loads, parameters, calls and returns)
- [ ] Complete type rules and type verifier coverage
- [ ] Control-flow graph and SSA
- [ ] Optimization passes and pass manager
- [ ] AIR serialization and compatibility policy

## M4 — Execution and native compilation
- [ ] Define target-independent runtime semantics and ABI
- [ ] Initial native backend integration (LLVM is permitted)
- [ ] Object emission and platform-linker integration
- [ ] Native AArch64 and x86-64 target support with executable tests
- [ ] Runtime implementation and runtime conformance tests
- [ ] Evaluate whether a custom machine-code backend is worth the maintenance cost

## M5 — Ecosystem
- [x] Initial SDK manifest contract and console project template (design foundation only)
- [ ] Implement manifest parser, validation and lockfile
- [ ] Standard library and package manager
- [ ] Debugger integration, formatter and language server
- [x] Browser terminal for existing compiler commands (not an OS shell)
- [ ] Generics, user-defined types, ownership and concurrency

## M6 — Self-hosting and platforms
- [ ] Complete and distribute a versioned SDK (compiler, stdlib, package manager and target toolchains)
- [ ] Compiler implementation in AETHER
- [ ] Bootstrap compiler builds the AETHER compiler
- [ ] Self-hosted compiler rebuilds itself with reproducibility checks
- [ ] WebAssembly and platform SDKs
- [ ] Document platform-specific system and ABI dependencies

## Performance track
- [x] Establish performance architecture and benchmark acceptance policy
- [x] Add canonical primitive and function type identities (initial TypeContext)
- [ ] Specify ownership, borrowing, aliasing and deterministic destruction
- [ ] Design typed HIR and typed SSA AIR for optimization
- [ ] Implement native backend and correct optimized executables
- [ ] Add reproducible benchmark suite against Rust and C++
- [ ] Optimize measured bottlenecks without changing defined program behavior

AETHER is not yet a complete compiler, native compiler, self-hosted language or production-ready platform. Runtime performance is unmeasured until native code generation and reproducible benchmarks exist. A milestone is not complete until code, tests and documentation agree.
