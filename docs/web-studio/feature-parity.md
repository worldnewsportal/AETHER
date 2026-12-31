# AETHER Studio — .NET Fiddle Feature Parity Plan

Status: **Architecture and acceptance plan.** This document does not claim that the listed features are implemented. The current browser IDE remains an early compiler front-end playground.

AETHER Studio should adopt the useful workflow capabilities demonstrated by .NET Fiddle while remaining an AETHER-first environment. It must not import .NET, C#, VB.NET, Roslyn, NuGet, or .NET IL as language/runtime dependencies. Equivalent concepts must use AETHER-owned formats and compiler artifacts.

## Product principles

- A shareable workspace represents a small, complete project, not only a single source snippet.
- The editor, project explorer, compiler, execution environment, output, debugger, and terminal are separate capabilities with explicit contracts.
- Every visible control must either work or be clearly marked unavailable; no decorative fake compiler/debugger controls.
- Browser execution must be sandboxed, resource-limited, cancellable, and isolated from the host OS.
- Native execution and performance claims must wait for a real native backend and reproducible benchmarks.
- Mobile portrait and landscape layouts must remain usable; project and file operations must not require a desktop.

## Feature mapping

| .NET Fiddle capability | AETHER Studio equivalent | Acceptance criteria |
|---|---|---|
| Write / Run / output | AETHER compile-and-run pipeline | Compile and execute AETHER programs; show stdout, stderr, exit status, diagnostics and timing separately. Until execution exists, label Run unavailable. |
| Language selector | AETHER language mode / future language editions | Select only supported AETHER language editions or profiles. Do not add unrelated languages merely to imitate the reference. |
| Project type selector | AETHER project templates | Start with Console and Library; add Web/Service only after the runtime and platform contracts exist. |
| Compiler selector | AETHER toolchain and target selector | Show actual installed/available compiler versions, target triples, optimization levels and backend availability. Never offer fictitious choices. |
| NuGet package picker | AETHER package manager | Search a trusted AETHER registry, pin versions, resolve transitive dependencies, verify hashes/signatures, create a lockfile and support offline cache. |
| Auto Run | Debounced Auto Check / Auto Run | Separate Auto Check from Auto Run. Auto Run is off by default, debounced, cancellable and rate-limited; execution only after a sandboxed runtime exists. |
| Convert C# / VB.NET | AETHER migration and syntax conversion tools | No fake direct conversion to unrelated languages. Future tools may convert between documented AETHER editions or provide best-effort importers with explicit loss reports. |
| Fork | Fork Project | Create an independent editable copy with provenance to the source project and a new project identity. |
| Save | Save Project | Persist multi-file projects locally first; later support authenticated cloud saves and version history. |
| Share Link | Share Project | Serialize a versioned project snapshot, not just one editor buffer; validate size and schema; support read-only and editable links. |
| Embed | Embeddable AETHER Playground | Provide a sandboxed iframe/widget with explicit permissions, theme, height, source visibility and Run/Check controls. |
| Collaborate | Live Collaboration | Multi-user editing with presence, conflict handling, permissions and audit-safe project ownership. Requires a collaboration service; not simulated locally. |
| Tidy Up | AETHER Formatter | Parse-aware formatting with stable output, configurable style and idempotence tests. Never use regex-only formatting for source semantics. |
| View IL | View AETHER IR / typed HIR / optimized AIR | Show real compiler-produced representations with source mapping and pass selection. Do not label AETHER IR as .NET IL. |
| File Explorer | Multi-file Project Explorer | Create files/folders, rename, move, copy path, delete with confirmation, switch files, show dirty state and preserve project structure. |
| File Read/Write | Sandboxed Project File API | Per-run virtual filesystem with quotas, path traversal protection, reset policy and no arbitrary host filesystem access. |
| Database Template | Database examples and adapters | Provide a mock/local database template first; real database access requires explicit service configuration, secrets isolation and network policy. |
| Header Directives | AETHER project configuration and source attributes | Use a typed project manifest for dependencies, target and build settings. Source attributes may be added only when specified by the language grammar. |
| Fiddle Helper | AETHER Playground SDK helpers | Small documented helpers for examples and UI integration, with stable API and no hidden global privileges. |
| Advanced Widget Builder | Playground Embed Builder | Configure an embeddable project widget and preview the exact sandboxed output. |
| Execution statistics | Build and runtime telemetry | Report measured compile/execute duration, peak memory and CPU only when the environment can measure them reliably; label unavailable metrics. |
| Access: Public | Project visibility and permissions | Public, unlisted and private visibility only when backed by real storage/authentication. Never imply privacy without enforcement. |
| Search / community examples | AETHER Example Gallery | Search curated, versioned examples with runnable test status and source attribution. |

## Delivery sequence

### Studio Foundation — next
1. Replace the single hard-coded `main.ae` entry with a project model and multi-file explorer.
2. Persist project snapshots in IndexedDB with schema versioning, migrations, import/export and recovery from interrupted writes.
3. Make New, Open, Save, Fork, Rename, Move, Copy Path and Delete operate on the project model.
4. Share complete project snapshots using a versioned format; add read-only/editable mode.
5. Add a real formatter only after the parser can safely format all supported syntax.

### Execution
1. Specify AETHER runtime semantics and a deterministic execution contract.
2. Implement an interpreter or bytecode VM as an explicitly transitional execution backend.
3. Run it inside a Web Worker with cancellation, instruction/time limits, memory limits, stdin/stdout/stderr and source locations.
4. Add execution tests, hostile-input tests and resource-exhaustion tests.
5. Only then enable Run and Auto Run.

### Compiler inspection and debugging
1. Expose compiler-produced typed HIR/AIR and optimization pass output.
2. Preserve source maps from source through IR and executable instructions.
3. Add VM breakpoints, step controls, stack frames, locals and watch expressions.
4. Add native debugger integration only with a native backend and supported debug information.

### Packages, templates and integrations
1. Implement manifest parsing, semantic versioning, dependency resolution and lockfiles.
2. Create an official package registry policy, reproducible package metadata and integrity verification.
3. Add Console and Library templates before networked Web/Service templates.
4. Add sandboxed file APIs and optional database adapters.
5. Build embed widgets and collaboration only after permission and storage architecture is ready.

## Security requirements

- Treat shared project contents, package metadata and source directives as untrusted input.
- Never evaluate project source in the IDE page's main JavaScript context.
- Do not expose browser cookies, local storage, host files, environment secrets or arbitrary network access to user programs.
- Enforce execution time, memory, instruction, output-size and file-size quotas.
- Resolve package dependencies deterministically and verify package integrity.
- Escape rendered diagnostics and source previews; avoid HTML injection.
- Make visibility, sharing and collaboration permissions explicit and enforce them server-side when cloud storage is introduced.

## Current implementation boundary

At the time this plan was added, the website has CodeMirror 6, a WebAssembly compiler supporting `lex`, `parse`, `check` and `ir`, local single-file save, source-only URL sharing, file upload/export, and an xterm.js-based virtual workspace. It does **not** yet execute AETHER programs, provide a real OS shell, support a multi-file project model, provide a debugger, resolve packages, or offer authenticated cloud collaboration. The current compiler output is not a native executable or .NET-style IL.

## Reference

The feature mapping is based on the official .NET Fiddle overview, feature guide, sharing guide, NuGet guide and file-access guide:
- https://dotnetfiddle.net/GettingStarted/
- https://dotnetfiddle.net/GettingStarted/FeaturesMore
- https://dotnetfiddle.net/GettingStarted/Sharing
- https://dotnetfiddle.net/GettingStarted/NuGetPackage
- https://dotnetfiddle.net/GettingStarted/FileAccess
