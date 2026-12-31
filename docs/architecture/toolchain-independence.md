# AETHER Toolchain Independence Policy

**Status:** Accepted project direction  
**Decision:** AETHER owns its language design and compiler front end. It may use mature external infrastructure for unusually expensive low-level tasks until replacing that infrastructure is justified.

## What must be AETHER-owned

The following define the identity and semantics of the language and must not be delegated to another language implementation:

- Language grammar and specification.
- Lexer, parser, AST and source diagnostics.
- Name resolution, type system and semantic analysis.
- AETHER Intermediate Representation (AIR), its verifier and optimization semantics.
- Compiler driver, command-line interface and build model.
- Standard-library API and package format/manager.
- Language tooling such as formatter and language-server behavior.
- Runtime semantics and public ABI contracts, even if an initial runtime implementation uses platform facilities.

AETHER source files are compiled as AETHER programs. They are not translated into Python, JavaScript, C or C++ source as the language's execution model.

## Where external infrastructure is allowed

The project may initially integrate established components when implementing them from scratch would consume disproportionate effort or create unnecessary risk:

- **Code generation:** LLVM may be used as an initial backend after AIR is sufficiently specified and verified.
- **Linking and object files:** platform linkers and object-file conventions may be used initially.
- **Debugging:** existing platform debugging protocols/tools may be integrated.
- **Operating systems:** system calls, C-compatible platform ABIs, graphics/audio APIs and device interfaces are external platform contracts, not language implementations.

Using LLVM means the first native backend depends on LLVM. It does not mean AETHER's grammar, semantics, compiler front end or source language are LLVM-based. This dependency must be explicit in build documentation and release requirements.

## Independence levels

1. **Language independence:** AETHER has its own syntax, semantics, type system and source format.
2. **Compiler independence:** AETHER owns its compiler front end, AIR and compiler driver.
3. **Native toolchain integration:** an external backend/linker may produce native executables.
4. **Self-hosting:** the compiler is implemented in AETHER and can compile a version of itself.
5. **Backend independence (optional long-term goal):** AETHER can emit machine code without LLVM.
6. **Platform independence:** multiple target platforms are supported through explicit target/ABI layers.

These are separate milestones. The project must not describe AETHER as fully self-hosted or fully independent of external toolchain components until the corresponding tests prove it.

## Bootstrap policy

The current compiler is implemented in C++23 as a bootstrap host program. This is an implementation detail, not the language's source syntax or runtime. The planned transition is to implement the compiler in AETHER, compile that implementation with the bootstrap compiler, and then use the resulting compiler to rebuild itself. Bootstrap reproducibility and semantic equivalence must be tested before claiming self-hosting.

## Non-goals

“Independent” does not mean that a compiler can execute without a processor, operating system, executable format, calling convention or platform interfaces. AETHER aims to own its language and core compiler technology while using documented platform contracts and selectively integrating mature infrastructure.
