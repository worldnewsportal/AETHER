# AETHER Standard Library

**Status: architecture plan only.** No production standard-library modules are implemented here yet.

The standard library will be versioned with the language edition and tested against the compiler/runtime ABI. Public APIs must have explicit ownership, error, concurrency and platform behavior.

## Planned module families

- `core`: primitive utilities, option/result types, conversions and invariants.
- `io`: streams, buffered I/O, filesystem abstractions and terminal output.
- `text`: UTF-8 strings, parsing, formatting and Unicode operations.
- `collections`: arrays, vectors, maps, sets and iterators.
- `math`: numeric functions, constants and checked operations.
- `time`: clocks, durations and calendar facilities.
- `sync`: atomics, locks, channels and task coordination.
- `net`: sockets, HTTP and protocol primitives, subject to platform support.
- `process`: process and environment APIs, subject to operating-system support.

## Acceptance requirements

Every module needs normative API documentation, source implementation, tests, error semantics, complexity notes, target support declarations and benchmarks where performance matters. Platform-specific APIs must not be represented as universally available.
