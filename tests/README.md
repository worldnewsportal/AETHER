# Tests

The current CI performs a clean CMake configure, compiles the bootstrap lexer with the required C++23 language mode, and runs the lexer smoke test against `examples/hello.ae`.

This is only the first test layer. Planned additions include:
- lexer unit tests for every token kind;
- indentation stack and malformed dedent tests;
- escaped and unterminated string tests;
- invalid-character diagnostics;
- parser golden tests;
- semantic negative tests;
- VM conformance tests;
- randomized lexer fuzzing.

A green smoke test must not be interpreted as proof that the full language or compiler is complete.
