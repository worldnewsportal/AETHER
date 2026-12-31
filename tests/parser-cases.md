# Parser test plan

The CI currently has a parser smoke test that parses `examples/hello.ae`. The following cases are acceptance targets for the next test expansion:

1. Parse a top-level immutable binding.
2. Parse a mutable binding.
3. Parse a typed function parameter and return annotation.
4. Parse nested if/else suites.
5. Parse nested while suites.
6. Parse operator precedence: multiplication before addition, comparisons after arithmetic, and boolean operators at lower precedence.
7. Parse function calls with zero, one and multiple arguments.
8. Reject missing expression after assignment.
9. Reject missing indentation after a suite colon.
10. Reject mismatched indentation and unterminated source constructs.

A smoke test passing is not equivalent to complete grammar conformance.
