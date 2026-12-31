# AETHER Ownership, Borrowing and Memory-Safety Contract (Design Draft)

Status: normative design direction for the language; implementation is not complete.

## Goals
AETHER targets predictable performance, deterministic resource lifetime, data-race freedom in safe code, and no mandatory tracing garbage collector. These are design goals, not claims about current implementation.

## Value categories
- Copy values: booleans, fixed-width integers, floats, and other explicitly declared bitwise-copy types.
- Move values: owned strings, dynamically sized containers, unique resources, and user-defined types unless they explicitly satisfy a future Copy contract.
- A move invalidates the source binding until it is reinitialized. Use-after-move is a compile-time error.
- Assignment to immutable let bindings is forbidden. var bindings permit reassignment subject to type and ownership rules.

## Borrowing
- Shared borrow: &T; any number of shared borrows may coexist while the owner is not mutably borrowed.
- Mutable borrow: &mut T; exclusive access, with no overlapping shared or mutable borrow.
- References cannot outlive their referent. The initial implementation should use lexical regions, then introduce explicit lifetime parameters only where inference cannot prove safety.
- Returning references to local stack storage is rejected.

## Aliasing and interior mutability
- Safe code follows the rule: either many shared references or one exclusive mutable reference for a given storage region.
- Interior mutability is an explicit library/compiler primitive with runtime or static enforcement; it is never silently inferred.
- Raw pointers and unchecked aliasing require an explicitly marked unsafe block. Unsafe operations must be auditable and documented.

## Destruction and resource management
- Owned values are destroyed deterministically at the end of their live region, in reverse initialization order.
- Early exits (return, break, continue, and error propagation) run required destructors exactly once.
- Destructors must not be invoked twice, and moved-from values are not destroyed as live owners.
- Resource acquisition APIs should support structured cleanup and error-safe initialization.

## Concurrency interaction
- Safe shared data must be immutable or protected by a type that establishes synchronization.
- Mutable state transfer between tasks requires ownership transfer or a synchronization primitive.
- The compiler must reject data races in safe code; unsafe is the explicit escape hatch.

## Generic and trait constraints
- Future traits may define Copy, Send, Sync, and destruction behavior, but these names and semantics must be finalized before public stabilization.
- Generic code must preserve the same ownership and aliasing guarantees after monomorphization.

## Open design decisions
- Whether region inference needs explicit lifetime syntax for advanced APIs.
- Whether pinning is required for self-referential and asynchronous state.
- Whether destructors are allowed to fail (recommended: no; cleanup failure must be reported separately).
- How FFI ownership contracts are expressed and verified.

## Acceptance criteria
No ownership feature is considered implemented until parser, type checker, borrow checker, MIR/typed AIR, runtime, and negative/positive tests agree. Benchmark claims are prohibited until optimized native executables are measured against equivalent Rust and C++ workloads.
