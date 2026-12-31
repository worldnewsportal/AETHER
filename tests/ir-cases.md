# AIR lowering cases

The `ir_smoke` CTest target runs `aether ir examples/hello.ae` and checks that the command exits successfully.

Expected structural properties:
- Module header is emitted.
- String and integer constants are represented.
- A comparison is emitted for the if condition.
- Conditional branches and labels are emitted.
- The print builtin is represented as a call.
