# AETHER Intermediate Representation (AIR)

**Status:** Initial textual lowering prototype plus a typed-instruction verification layer. AIR is an internal compiler representation, not yet a stable serialized ABI.

## Goals
- Keep source-language semantics separate from target machine details.
- Give optimization passes a deterministic instruction stream.
- Make control flow explicit through labels and branches.
- Preserve source diagnostics in later revisions.

## Initial instruction families
- Constants: `const.i64`, `const.f64`, `const.string`, `const.bool`
- Values: `load`, `store`
- Arithmetic: `add`, `sub`, `mul`, `div`, `rem`, `neg`
- Comparisons: `cmp.eq`, `cmp.ne`, `cmp.lt`, `cmp.le`, `cmp.gt`, `cmp.ge`
- Boolean: `and`, `or`, `not`
- Calls and returns: `call`, `ret`
- Control flow: labels, `br`, `br_if`
- Function boundaries: `func.begin`, `func.end`, `param`

## Structural verifier
The structural verifier checks the module header, unique temporary definitions, use-before-definition, unique labels, branch targets and balanced function markers. It does not prove dominance, reachability, SSA, ABI correctness or memory safety.

## Typed AIR verification layer

A strict typed verifier has been introduced for an explicitly typed instruction subset. Typed opcodes carry their operand/result type in the opcode, for example:

- `add.i64`, `sub.i64`, `mul.i64`, `div.i64`, `rem.i64`
- `add.f64`, `sub.f64`, `mul.f64`, `div.f64`
- `cmp.lt.i64`, `cmp.eq.f64` (comparison results are `bool`)
- `and.bool`, `or.bool`, `not.bool`
- `neg.i64`, `neg.f64`

The verifier tracks the type of each temporary, checks operand count and operand types, derives result types, rejects untyped arithmetic/boolean/comparison operators in typed mode, and requires `br_if` conditions to be `bool`.

This is an incremental foundation, **not yet end-to-end typed AIR**: the current AST lowerer still emits the original untyped arithmetic operations and does not yet provide typed variable loads, parameter values, call signatures or return validation at the AIR level. The semantic analyzer remains the current source-level type checker. These gaps must be closed before Typed AIR can be marked complete.

## Current limitations
- AIR is textual and register-like, but not SSA.
- Typed verification currently covers a defined primitive instruction subset only.
- No dominance analysis, phi nodes, CFG object model, serialization format or optimization pass manager.
- Calls and variables are lowered symbolically; ABI lowering and machine-code emission do not exist.
- Short-circuit evaluation for `and` and `or` is not guaranteed by the first lowering pass.

## Acceptance checks
- Every supported AST expression produces deterministic IR.
- If/else and while statements produce explicit control-flow labels.
- Unsupported AST nodes produce diagnostics rather than silently disappearing.
- Structural and typed verifiers reject malformed IR within their documented scopes.
