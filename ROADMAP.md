# AETHER Roadmap

Status: **Done** means implemented and covered by the current CI; **In progress** means implementation exists but coverage or hardening remains; **Planned** means not implemented.

The project's independence boundaries and allowed external infrastructure are defined in [Toolchain Independence Policy](docs/architecture/toolchain-independence.md). Performance requirements are defined in [Performance Architecture](docs/architecture/performance.md). The online IDE feature plan is defined in [AETHER Studio Feature Parity](docs/web-studio/feature-parity.md). The complete feature catalog, including editor micro-features, runtime, debugger, packages, collaboration and classroom scope, is defined in [Complete Feature Catalog](docs/web-studio/complete-feature-catalog.md).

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
- [x] Assignment statements with immutable/mutable binding enforcement and type checks
- [x] Generic function declarations with inferred and explicit type arguments (front-end subset)
- [x] Generic struct declarations, field type checks and type-constructor arity validation
- [x] Marker trait declarations, exact impl registration and generic trait-bound checks (no methods or dynamic dispatch)
- [ ] Trait methods, associated types, coherence, generic methods and complete type validation
- [ ] Definite assignment and richer inference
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
- [x] Generic functions, explicit/inferred type arguments, generic struct declarations, positional construction and field access (front-end/AIR subset; no native execution or monomorphization)
- [ ] Enums, trait methods/associated types, ownership and concurrency

## M6 — Self-hosting and platforms
- [ ] Complete and distribute a versioned SDK (compiler, stdlib, package manager and target toolchains)
- [ ] Compiler implementation in AETHER
- [ ] Bootstrap compiler builds the AETHER compiler
- [ ] Self-hosted compiler rebuilds itself with reproducibility checks
- [ ] WebAssembly and platform SDKs
- [ ] Document platform-specific system and ABI dependencies

## M7 — AETHER Studio project workspace
- [ ] Multi-file project model and file explorer
- [ ] IndexedDB persistence with versioned snapshots and recovery
- [ ] Project templates (Console, Library; other types only when supported)
- [ ] Project save, fork, import, export and full-project share links
- [ ] Read-only and editable share modes
- [ ] Parse-aware formatter with idempotence tests
- [ ] AETHER IR / typed HIR / AIR inspection
- [ ] Embed widget builder with sandboxed iframe permissions
- [ ] Execution statistics with truthful availability labels
- [ ] Example gallery and project search

## M8 — AETHER Studio execution and collaboration
- [ ] Specify execution contract and implement transitional interpreter/bytecode VM
- [ ] Web Worker isolation, cancellation and resource quotas
- [ ] stdin, stdout, stderr and exit-code integration
- [ ] Auto Check and Auto Run with debounce and execution safeguards
- [ ] VM debugger: breakpoints, stepping, call stack, locals and watches
- [ ] Sandboxed project file API and virtual filesystem quotas
- [ ] Package manager: registry, version resolution, lockfile and integrity verification
- [ ] Project configuration and dependency metadata
- [ ] Database examples/adapters with explicit security model
- [ ] Live collaboration, presence and conflict handling
- [ ] Public/unlisted/private access backed by real authorization

## M9 — AETHER Learning and community
- [ ] Teacher/student accounts and scoped classroom membership
- [ ] Classroom lifecycle: create, invite, rename, clone, archive, restore, share and delete
- [ ] AETHER assignments with drafts, preview, publish/unpublish and due dates
- [ ] Starter projects, attachments, test cases and hidden tests
- [ ] Submission workflow, status queues, resubmission and teacher feedback
- [ ] Automated evaluation, grading and student reports
- [ ] Assignment import/export (versioned JSON and PDF)
- [ ] Public AETHER example gallery, search, filtering and sorting
- [ ] Author/package profiles, moderation and reporting

## Performance track
- [x] Establish performance architecture and benchmark acceptance policy
- [x] Add canonical primitive and function type identities (initial TypeContext)
- [x] Publish initial ownership/borrowing/aliasing design contract
- [ ] Implement ownership, borrowing, aliasing and deterministic destruction
- [ ] Design typed HIR and typed SSA AIR for optimization
- [ ] Implement native backend and correct optimized executables
- [ ] Add reproducible benchmark suite against Rust and C++
- [ ] Optimize measured bottlenecks without changing defined program behavior

AETHER is not yet a complete compiler, native compiler, self-hosted language or production-ready platform. Runtime performance is unmeasured until native code generation and reproducible benchmarks exist. A milestone is not complete until code, tests and documentation agree.
