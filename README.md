# AETHER

AETHER is an independent, general-purpose programming-language project. Its long-term goals are a self-hosted compiler, native code generation, a runtime, a standard library, and cross-platform SDKs.

> **Current status:** early bootstrap. The repository contains a C++23 bootstrap lexer and an initial recursive-descent parser/AST. It is not yet a complete compiler, native compiler, self-hosted implementation, or production language.

## Design principles

- Python-inspired, indentation-sensitive syntax with a language specification owned by this project.
- Static typing with inference as a design goal.
- A custom compiler pipeline and custom intermediate representation.
- No LLVM or GCC as AETHER code-generation backends.
- Bootstrap tools are temporary implementation tools; the eventual compiler is intended to be self-hosted.
- Native targets and platform SDKs are added only when tested on real target environments.

## Bootstrap commands

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure

./build/aether lex examples/hello.ae
./build/aether parse examples/hello.ae
```

The lexer recognizes identifiers, numeric and string literals, keywords, punctuation, operators, newlines, indentation and dedentation. The parser builds an AST for the currently implemented declarations, functions, conditionals, loops, returns and expressions. This parser is an early milestone and does not yet perform semantic type checking or execution.

## Repository map

- `docs/spec/`: normative language design.
- `docs/architecture/`: compiler and runtime architecture.
- `src/`: bootstrap compiler implementation.
- `examples/`: AETHER source examples.
- `tests/`: automated tests and test plans.
- `ROADMAP.md`: staged milestones and acceptance criteria.

## Independence statement

AETHER source programs are not translated to Python, JavaScript, C, or C++. The current bootstrap compiler components are implemented in C++23 so they can run as native host tools. This is a bootstrap implementation dependency, not the target language semantics. Full independence requires a self-hosted compiler and independently implemented runtime and backends; those milestones are not complete.

## License

MIT. See `LICENSE`.
