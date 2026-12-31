# AETHER Benchmark Suite

This directory will contain reproducible performance tests for AETHER programs once native execution is available.

## Rules

- Never report runtime performance from the current lexer/parser prototype as AETHER program runtime performance.
- Keep benchmark algorithms and inputs equivalent across AETHER, Rust and C++.
- Verify outputs before timing.
- Record CPU, OS, compiler versions, optimization options, target features, input sizes and repetitions.
- Report median and dispersion; do not select the fastest single run.
- Separate runtime, compile time, peak memory, startup and binary size.
- Keep microbenchmarks and application-style workloads separate.

## Planned groups

1. integer and floating-point computation;
2. loops, branches and function calls;
3. arrays, slices, strings and collections;
4. allocation and memory throughput;
5. recursion and generic specialization;
6. dynamic dispatch;
7. concurrency and synchronization;
8. startup and executable size.

The first executable benchmark suite will be added after AETHER has a working native backend. Until then, this directory records the methodology, not measured performance.
