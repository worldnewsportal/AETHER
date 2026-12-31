# AETHER

AETHER is an independent, general-purpose programming-language project. It has its own language specification, syntax, compiler front end, semantic analysis and intermediate representation. Its long-term goals include a self-hosted compiler, native compilation, a runtime, a standard library and cross-platform tooling.

> **Current status:** early C++23 bootstrap compiler. The repository contains a lexer, recursive-descent parser/AST, an initial semantic analyzer, a textual AIR lowering pass and structural/typed AIR verification foundations. It is not yet a complete compiler, native compiler, self-hosted implementation or production language.

## Design principles

- AETHER owns its syntax, grammar, type system and language semantics.
- The lexer, parser, semantic analyzer, compiler driver and AIR are AETHER project components.
- AETHER source programs are not defined as Python, JavaScript, C or C++ programs and are not transpiled to those languages.
- Mature external infrastructure is allowed for expensive low-level tasks. LLVM may be used as the initial native code-generation backend; platform linkers and debugging tools may also be integrated.
- External backend use is a documented toolchain dependency, not a claim that the language itself is built on that backend.
- The compiler is currently bootstrapped in C++23. Self-hosting is a future milestone, not a current property.
- Native targets and platform SDKs are added only when tested on real target environments.
- Performance is a first-class design requirement. AETHER targets competitive optimized native performance against Rust and C++; any claim of matching or exceeding Rust must be supported by reproducible benchmarks.
- High-level abstractions should avoid mandatory runtime overhead where semantics permit. Memory safety, correctness and predictable behavior must not be sacrificed for benchmark results.

See [Performance Architecture](docs/architecture/performance.md), the [Toolchain Independence Policy](docs/architecture/toolchain-independence.md), and the [SDK foundation](sdk/README.md).

## Build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure

./build/aether lex examples/hello.ae
./build/aether parse examples/hello.ae
./build/aether check examples/hello.ae
./build/aether ir examples/hello.ae
```

## Current compiler pipeline

- Lexer: identifiers, literals, keywords, punctuation, operators, newlines, indentation and dedentation.
- Parser: initial declarations, functions, conditionals, while loops, returns and expressions.
- Semantic analysis: lexical scopes, primitive expression types, function signatures, inferred/explicit generic arguments, generic struct validation/construction/field access, and marker-trait bounds with exact impl registration. Trait methods, monomorphization, native execution and complete type checking are not implemented.
- AIR: first textual lowering of constants, loads/stores, arithmetic, comparisons, calls, returns, if/else and while control flow.
- AIR verifier: checks module structure, temporary register definitions/uses, branch labels and function boundaries. Typed-instruction verification is a foundation, not end-to-end typed SSA.

## Repository map

- `docs/spec/`: normative language design.
- `docs/architecture/`: compiler, semantic analysis, AIR and toolchain architecture.
- `src/`: bootstrap compiler implementation.
- `examples/`: AETHER source examples.
- `tests/`: automated tests and test plans.
- `benchmarks/`: performance benchmark policy and future suite.
- `sdk/`: initial SDK manifest contract, console project template and standard-library architecture.
- `ROADMAP.md`: staged milestones and acceptance criteria.

## Independence statement

AETHER already has a project-owned language specification, lexer, parser, semantic analyzer, an initial generic-function/type-constructor front end and initial AIR lowering. The current compiler host is C++23, and native code generation has not yet been implemented. The browser workspace includes CodeMirror 6 and a limited AETHER command terminal; it is not a general-purpose OS shell. The SDK directory currently contains a draft manifest contract and starter template, not an installable SDK or implemented standard library. The project permits LLVM as a possible initial backend and platform linkers as integration components. Therefore AETHER is an independently designed language with its own early compiler front end, but it is **not yet self-hosted and does not yet have a complete independent native toolchain**.

## License

MIT. See `LICENSE`.
