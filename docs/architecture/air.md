# AETHER Intermediate Representation (AIR)

**Status:** Initial textual lowering prototype with a structural verifier. AIR is an internal compiler representation, not yet a stable serialized ABI.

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

The current verifier checks:
- Exactly one module header, in the first instruction position.
- Temporary register definitions are unique.
- Every temporary register use follows a definition in the textual instruction stream.
- Labels are unique and all branch targets exist.
- Function begin/end markers are balanced and names match.

The verifier is intentionally conservative and only validates the current textual AIR format. It does not yet prove type correctness, dominance, control-flow reachability, SSA properties, calling-convention correctness or memory safety.

## Current limitations
- The representation is textual and register-like, but it is not yet SSA.
- Values are currently untyped at the instruction level.
- There is no dominance analysis, phi-node support, serialization format or optimization pass manager.
- Calls and variables are lowered symbolically; ABI lowering and machine-code emission do not exist yet.
- Short-circuit evaluation for `and` and `or` is not yet guaranteed by this first lowering pass.

## Acceptance checks
- Every supported AST expression produces deterministic IR.
- If/else and while statements produce explicit control-flow labels.
- Unsupported AST nodes produce diagnostics rather than silently disappearing.
- Malformed IR is rejected by the structural verifier.
