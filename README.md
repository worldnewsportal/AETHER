# AETHER

AETHER is an independent, general-purpose programming-language project. Its long-term goals are a self-hosted compiler, native code generation, a runtime, a standard library, and cross-platform SDKs.

> **Current status:** early C++23 bootstrap compiler. The repository contains a lexer, recursive-descent parser/AST, an initial semantic analyzer, and a first textual AIR lowering pass. It is not yet a complete compiler, native compiler, self-hosted implementation, or production language.

## Design principles

- Python-inspired, indentation-sensitive syntax with a language specification owned by this project.
- Static typing with inference as a design goal.
- A custom compiler pipeline and custom intermediate representation.
- No LLVM or GCC as AETHER code-generation backends.
- Bootstrap tools are temporary implementation tools; the eventual compiler is intended to be self-hosted.
- Native targets and platform SDKs are added only when tested on real target environments.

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
- Semantic analysis: initial scopes, symbol lookup, primitive expression types, function signatures and argument checks. This is incomplete and must be expanded.
- AIR: first textual lowering of constants, loads/stores, arithmetic, comparisons, calls, returns, if/else and while control flow.

## Repository map

- `docs/spec/`: normative language design.
- `docs/architecture/`: compiler, semantic analysis and AIR design.
- `src/`: bootstrap compiler implementation.
- `examples/`: AETHER source examples.
- `tests/`: automated tests and test plans.
- `ROADMAP.md`: staged milestones and acceptance criteria.

## Independence statement

AETHER source programs are not translated to Python, JavaScript, C, or C++. The current bootstrap compiler is implemented in C++23 so it can run as a native host tool. This is a bootstrap implementation dependency, not the target language semantics. Full independence requires a self-hosted compiler and independently implemented runtime and backends; those milestones are not complete.

## License

MIT. See `LICENSE`.
