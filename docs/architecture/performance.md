# AETHER Performance Architecture

Status: **Design baseline**. This document defines requirements and acceptance gates; it does not claim that the current prototype achieves native performance.

## 1. Performance objective

AETHER targets competitive optimized native performance against Rust and C++ on equivalent workloads. The ambition is to match or exceed them in selected workloads, but no speed claim is valid until native code generation exists and reproducible benchmarks demonstrate it.

Performance is a first-class language and compiler requirement. It must not be treated as a final optimization pass.

## 2. Non-negotiable principles

1. **No mandatory garbage collector.** The language must support deterministic resource management and predictable memory costs. Optional managed facilities may be considered only if they do not impose overhead on programs that do not use them.
2. **Zero-cost abstractions.** High-level language features should compile away when their semantics permit it. Abstraction must not imply hidden allocation, dynamic dispatch or runtime bookkeeping by default.
3. **Static dispatch by default.** Generic and statically known calls should be resolved at compile time. Dynamic dispatch remains available where explicitly useful.
4. **Ownership and borrowing.** The type and memory model must prevent invalid memory access while allowing predictable native layouts and deterministic destruction. The exact rules must be specified and tested before being frozen.
5. **No implicit expensive work.** Copies, allocations, conversions, synchronization and bounds checks must have explicit, documented semantics. Safe checks may be optimized away only when the compiler proves that doing so preserves behavior.
6. **Native optimization.** AIR must preserve enough type, aliasing, control-flow and layout information for strong optimization. Optimization must preserve AETHER's defined behavior.
7. **Target-aware code generation.** CPU features, vectorization, register allocation, calling conventions and ABI details belong in a target backend, not in source-language semantics.
8. **Predictable runtime.** Core language constructs should not require a large runtime. Runtime services are introduced only for features that need them.
9. **Concurrency without accidental serialization.** The language and runtime must make parallel execution possible without mandatory global locks.
10. **Correctness before unsafe optimization.** Fast-math, unchecked memory operations or undefined behavior must never be silently enabled as a shortcut to benchmark wins.

## 3. Compiler architecture for speed

The intended native pipeline is:

`AETHER source -> AST -> typed HIR -> typed AIR/SSA -> optimization pipeline -> target backend -> object file -> platform linker`

- **Typed HIR:** preserve resolved types, generic substitutions, ownership/borrowing facts and source locations.
- **Typed AIR/SSA:** explicit control-flow graph, typed values, explicit memory effects and verifiable invariants.
- **Optimization pipeline:** constant folding, dead-code elimination, inlining, specialization, loop transformations, escape analysis, devirtualization and vectorization when legal and profitable.
- **Backend:** begin by evaluating LLVM as the initial native backend. LLVM is infrastructure, not AETHER's language definition. Backend choice must be measured.
- **Linking:** integrate platform linkers and system ABIs; do not pretend these platform contracts can be eliminated.

The current textual AIR prototype is not yet this pipeline. A typed SSA design and verifier are prerequisites.

## 4. Memory and abstraction model

The language design must decide and document:
- value versus reference semantics;
- ownership transfer and borrowing;
- lifetime and aliasing rules;
- stack and heap allocation behavior;
- deterministic destruction and resource cleanup;
- array, slice, string and collection layouts;
- optional bounds-check elimination with proof;
- explicit unsafe boundaries, if any.

Do not implement a borrow checker as a superficial Rust clone. Specify AETHER's own rules, prove their consistency with tests, and evaluate their usability and generated-code quality.

## 5. Benchmark policy

No performance claim is accepted without:
- a reproducible benchmark source and exact compiler options;
- identical algorithms, input sizes and observable outputs;
- optimized release builds for every compared compiler;
- warm-up where relevant and multiple measured repetitions;
- median and dispersion, not a single best run;
- CPU, OS, compiler versions and target features recorded;
- correctness checks before timing;
- separate reporting for runtime, compile time, peak memory, startup and binary size.

Compare against stable Rust and a current C++ compiler on the same machine. Use appropriate equivalent optimization settings. Do not compare a debug build against an optimized release build.

Initial benchmark groups:
- integer and floating-point compute;
- tight loops and branches;
- arrays, slices, strings and collections;
- allocation and memory throughput;
- recursion and function-call overhead;
- generic specialization and dynamic dispatch;
- concurrency and synchronization;
- startup time and executable size.

A benchmark suite must include both microbenchmarks and representative application workloads. Avoid optimizing only for synthetic tests.

## 6. Current status and gates

The current project has an early C++23 bootstrap compiler, initial AST and semantic analysis, and a textual AIR prototype. It does not yet emit native machine code or execute AETHER programs natively. Therefore runtime speed is currently **unmeasured**.

Performance gates:
- **Gate A:** freeze the core type and memory semantics before backend-specific optimization.
- **Gate B:** complete typed HIR/AIR and control-flow/SSA verification.
- **Gate C:** produce correct native executables for at least one target.
- **Gate D:** establish reproducible benchmark baselines against Rust and C++.
- **Gate E:** optimize measured bottlenecks and require correctness plus regression checks for every optimization.

AETHER must not claim Rust-level or better performance until Gate D produces evidence.
