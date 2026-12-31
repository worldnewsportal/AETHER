# What “independent” means for AETHER

A programming language cannot execute without some physical and operating-system interface. AETHER's independence target is therefore defined precisely:

1. **Language independence:** grammar, semantics, type system and module rules are specified by AETHER.
2. **Compiler independence:** parsing, semantic analysis, IR, optimization and code generation are implemented by this project, not delegated to another language compiler.
3. **Runtime independence:** AETHER owns its runtime and execution model; OS calls are isolated behind documented platform interfaces.
4. **Self-hosting:** the compiler is eventually implemented in AETHER and can rebuild itself reproducibly.
5. **Platform integration:** generated programs may use platform ABIs, system libraries, SDKs and signing tools. These are platform boundaries, not alternate AETHER compilers.

The current C++23 lexer is a bootstrap component. It does not satisfy self-hosting or full independence. This repository must report those limitations honestly until the corresponding tests pass.
