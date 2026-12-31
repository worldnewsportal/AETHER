# Semantic acceptance cases

The initial semantic analyzer is expected to support these checks:

- A local binding can refer to an earlier declaration in its scope.
- An unknown identifier is rejected.
- Duplicate names in the same scope are rejected.
- A nested block can read an outer binding.
- A nested block may shadow an outer binding.
- Integer, float, string and boolean literals receive primitive types.
- A typed function call checks argument count and argument types.
- An if/while condition must be bool.
- A return expression must match the function's declared return type.
- The built-in print intrinsic accepts arbitrary argument types.

This list is a test plan, not evidence that every case is covered by automated tests yet.
