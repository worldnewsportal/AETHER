# AETHER Studio — Complete Feature Catalog

Status: **Specification and acceptance catalog only.** This file records the complete product scope to implement. A listed feature is not implemented merely because it appears here. The current Studio is still an early AETHER compiler playground.

## 1. Scope and non-negotiable language boundary

AETHER Studio is a complete online development environment for **AETHER and AETHER projects only**.

- Do not add C, C++, C#, VB.NET, F#, Python, JavaScript, Rust, or other language modes to imitate reference products.
- Do not depend on .NET, Roslyn, NuGet, or .NET IL.
- Translate useful concepts into AETHER-native equivalents: package registry, compiler profiles, typed HIR/AIR inspection, AETHER project templates, AETHER runtime, AETHER debugger and AETHER SDK.
- CodeMirror 6 and xterm.js may remain editor/terminal interface components. They are not the AETHER compiler, runtime or operating-system shell.
- The website must be fully usable on mobile portrait and landscape as well as desktop.
- Every control must be functional or visibly marked unavailable. No fake Run, Debug, terminal, metrics, cloud-save or collaboration behavior.
- Security, correctness and deterministic behavior take priority over convenience and benchmark appearance.

This catalog combines the documented workflows of OnlineGDB and .NET Fiddle. It includes OnlineGDB's classroom/assignment product as an optional AETHER learning module, not as a prerequisite for the core IDE.

## 2. Workspace shell and navigation

- [ ] Product home, dashboard and recent projects.
- [ ] Create project, open project, import project and open example.
- [ ] Project breadcrumb and current project/file identity.
- [ ] Top command bar with Run, Debug, Stop, Save, Share, Fork, Download and settings.
- [ ] Command palette with searchable actions.
- [ ] Context menus for project, folders, files, tabs and editor selections.
- [ ] Resizable and hideable panels; restore default layout.
- [ ] Separate workspace pages/panels for editor, project explorer, compiler, runtime, debugger, terminal, packages, documentation and settings.
- [ ] Multiple editor tabs, split editor, pinned tabs, dirty indicators and close confirmation.
- [ ] Recent files, recently opened projects and navigation history.
- [ ] Status bar with line/column, selection, indentation, encoding, line endings, language edition, compiler profile and current build state.
- [ ] Notifications, confirmation dialogs, progress indicators and actionable error messages.
- [ ] Responsive mobile layout: compact navigation in portrait; expanded multi-panel workspace in landscape.
- [ ] Accessible keyboard navigation, focus indicators, screen-reader labels and touch-sized controls.

## 3. Source editor — small details included

- [ ] AETHER syntax highlighting based on the official grammar.
- [ ] Correct tokenization for comments, strings, escapes, numbers, keywords, operators, types and declarations.
- [ ] Code folding for functions, blocks, modules and comments.
- [ ] Line numbers, active-line highlight, bracket matching and indentation guides.
- [ ] Automatic indentation and configurable tab width / spaces.
- [ ] Word wrap toggle and horizontal scrolling.
- [ ] Font family, font size, font weight and line height settings.
- [ ] Dark, light and additional accessible themes.
- [ ] Vim and Emacs keybinding modes, alongside the default mode.
- [ ] Configurable keyboard shortcuts and shortcut reference.
- [ ] Find, replace, find next/previous, regex search where safe, and search across project files.
- [ ] Multi-cursor editing, column selection, duplicate line, move line, comment/uncomment and code selection helpers.
- [ ] Undo/redo history and recovery of unsaved edits.
- [ ] Auto-completion for keywords, identifiers, symbols, members, modules and imported package APIs.
- [ ] Signature help, parameter hints, hover documentation and quick information.
- [ ] Go to definition, go to declaration, find references, rename symbol and document symbols.
- [ ] Inline diagnostics, error/warning markers, problem list and navigation between diagnostics.
- [ ] Quick fixes and code actions when supported by compiler diagnostics.
- [ ] Snippets and project-template insertion.
- [ ] AETHER formatter / Beautify with configurable formatting rules, stable output and idempotence tests.
- [ ] Format document, format selection and format on save.
- [ ] Read-only mode for shared examples and externally controlled project snapshots.
- [ ] Editor settings persist per user/device and can be reset.
- [ ] Import/open source files; download one file or all project files.
- [ ] Encoding and line-ending handling with explicit conversion, not silent corruption.

## 4. Project and file explorer

- [ ] Real multi-file project tree, not a hard-coded single main.ae row.
- [ ] Create, open, close, rename, duplicate, move and delete files.
- [ ] Create, rename, move and delete folders.
- [ ] Drag-and-drop file/folder movement with confirmation for destructive operations.
- [ ] Upload multiple files and folders where browser support allows.
- [ ] Download individual files and complete project archive.
- [ ] Copy relative path, copy absolute virtual path and reveal active file in tree.
- [ ] File-type icons, modified markers, selected state and unsaved-change markers.
- [ ] Project-wide search and replace.
- [ ] Ignore rules and generated/build folders.
- [ ] Project manifest, source directories, tests, examples, assets and package lockfile.
- [ ] Project templates: Console, Library, Test Suite, Playground; later Web/API/GUI templates only when their runtimes exist.
- [ ] Project settings: project name, entry point, AETHER edition, compiler profile, target, build mode, optimization, diagnostics and dependencies.
- [ ] IndexedDB persistence for anonymous local projects, with schema versions, migrations, autosave, recovery and quota handling.
- [ ] Import/export with a versioned project archive format and validation.
- [ ] Project history and snapshots; later server-backed version history.
- [ ] Fork project into a separate identity while retaining source attribution.
- [ ] Project duplication, rename, archive and delete with recovery/confirmation policy.

## 5. Compiler, build and toolchain controls

- [ ] Real AETHER compile action and separate Check action.
- [ ] Build and rebuild project; build active file only where semantics allow.
- [ ] Compiler stage selector: lex, parse, semantic analysis, typed HIR, AIR, optimization and code generation as those stages become real.
- [ ] Compiler version selection only for versions actually built and available.
- [ ] AETHER language edition/profile selection only for specified editions.
- [ ] Target selection by supported target triple, architecture and platform.
- [ ] Build modes: debug, release and explicitly defined custom profiles.
- [ ] Optimization levels tied to implemented optimizer settings.
- [ ] Warnings, diagnostics severity and strictness configuration.
- [ ] Build configuration and per-project compiler options.
- [ ] Extra compiler flags only through a validated allowlist/schema; never pass arbitrary shell text to a host shell.
- [ ] Build logs, diagnostics, source locations, related notes and error codes.
- [ ] Clear build output, rerun build and preserve previous build log history.
- [ ] Build cancellation and status reporting.
- [ ] Reproducible build metadata and compiler/toolchain provenance.
- [ ] Cache status and cache invalidation explanations.
- [ ] No unsupported compiler/backend/target choice displayed as available.

## 6. Program execution and interactive console

- [ ] Real Run action that executes AETHER programs; do not alias Check to Run.
- [ ] Run current project entry point and run selected test/example.
- [ ] Run with graphical display when a supported AETHER graphics runtime exists.
- [ ] Separate stdin, stdout, stderr, compiler diagnostics and debug console.
- [ ] Text-input mode and interactive terminal-input mode.
- [ ] Command-line arguments editor and environment configuration with secret-safe handling.
- [ ] Exit code, run status, start/end timestamps and elapsed time.
- [ ] Stop/cancel running program and terminate worker/process safely.
- [ ] Runtime error display with stack trace and source mapping.
- [ ] Standard input can be preloaded or entered interactively.
- [ ] Output clear, copy, download and preserve-on-rerun options.
- [ ] Output size limits and visible truncation notices.
- [ ] Execution time, instruction and memory limits.
- [ ] Per-run isolated filesystem; deterministic reset/retention policy.
- [ ] No access to host files, browser cookies, page storage, secrets or arbitrary network by default.
- [ ] Auto Check on edit (debounced) and optional Auto Run only after safe execution exists; off by default, cancellable and rate-limited.
- [ ] Execution result caching only when input, source, dependencies and runtime identity match.
- [ ] Run history and reproducible run configuration.

**Execution implementation rule:** an interpreter/bytecode VM may be used as an explicitly transitional execution backend. It must preserve specified AETHER semantics and must not be represented as the final native compiler. The final native path must be separately implemented and tested.

## 7. Debugger and program inspection

- [ ] Real Debug action backed by executable instructions and source/debug metadata.
- [ ] Set, enable, disable and remove line breakpoints.
- [ ] Conditional breakpoints and hit counts when supported.
- [ ] Start, pause, continue, restart, stop, step over, step into and step out.
- [ ] Current instruction/source line marker.
- [ ] Call stack with frame navigation.
- [ ] Local variables, parameters, globals and scope-aware values.
- [ ] Watch expressions and expression evaluation in the selected frame.
- [ ] Breakpoints and watchpoints where the backend supports them.
- [ ] Register view only on native targets where registers are meaningful and exposed.
- [ ] Memory view only with safe, valid debugger access.
- [ ] Debug console and debugger event log.
- [ ] Inspect AETHER types, object layout and ownership/lifetime information when specified.
- [ ] Display optimized-out/unavailable values honestly.
- [ ] Debugger must not fabricate variables, registers, frames or source locations.
- [ ] VM debugger first; native debugger integration later with real debug information.

## 8. Intermediate representation and compiler learning tools

- [ ] View tokens and lexical diagnostics.
- [ ] View AST as tree and structured text.
- [ ] View semantic symbol table and inferred/declared types.
- [ ] View typed HIR and AIR with syntax highlighting.
- [ ] View control-flow graph and SSA form when implemented.
- [ ] View each optimization pass before/after.
- [ ] View generated assembly and object metadata when native backend exists.
- [ ] Source-to-IR and IR-to-source location mapping.
- [ ] Search/copy/download compiler representations.
- [ ] Clearly identify which representation is canonical, experimental or unavailable.
- [ ] Never call AETHER IR “.NET IL”; use AETHER's own terminology and formats.

## 9. Terminal and developer utilities

- [ ] xterm.js terminal interface with configurable theme, font size and weight.
- [ ] Real AETHER tool commands with help, history, autocomplete and clear screen.
- [ ] Project-scoped virtual filesystem commands.
- [ ] Commands for project build, check, run, test, format, package and documentation once implemented.
- [ ] Interactive stdin connected to the running AETHER program.
- [ ] Terminal resize, copy/paste, selection, scrollback and keyboard controls.
- [ ] Multiple terminal sessions and named tasks when execution architecture supports them.
- [ ] Terminal output linked to source diagnostics.
- [ ] Distinguish the AETHER project terminal from a host OS shell.
- [ ] Do not claim Bash, Linux, PTY, apt, system process access or a real shell unless a secured backend actually provides them.

## 10. Packages, dependencies and project directives

- [ ] AETHER package registry and package search.
- [ ] Search by package name, description, publisher, tag and compatibility.
- [ ] Select package version and inspect release metadata.
- [ ] Add/remove/update packages through UI and manifest.
- [ ] Semantic version constraints and deterministic dependency resolution.
- [ ] Lockfile, transitive dependency graph and conflict diagnostics.
- [ ] Package cache and offline mode.
- [ ] Package integrity hashes, publisher identity, signing/trust policy and vulnerability metadata.
- [ ] Dependency license and provenance view.
- [ ] Package uploader/publisher workflow with validation.
- [ ] Project-level configuration directives in a typed manifest.
- [ ] Optional source annotations only if defined by AETHER grammar and compiler semantics.
- [ ] Never auto-select an unpinned latest dependency for reproducible builds.
- [ ] No NuGet dependency or NuGet package compatibility requirement.

## 11. Standard library helpers, files and databases

- [ ] Documented AETHER Playground helper library for examples and output formatting.
- [ ] Structured output: tables, trees, JSON, charts and rich result cards where useful.
- [ ] File read/write API through a per-run sandbox.
- [ ] Per-project/per-run virtual filesystem with quotas and safe path normalization.
- [ ] File upload/download APIs exposed only through explicit user actions and permissions.
- [ ] Database example templates with seeded sample data.
- [ ] AETHER database client interfaces and supported drivers when implemented.
- [ ] Local/in-memory database template for safe examples.
- [ ] Optional remote database connectors with explicit credentials, secret storage and network policy.
- [ ] Database query/result viewer and table output helper.
- [ ] ORM/data-mapping integrations only as AETHER packages, not as borrowed .NET runtime components.
- [ ] No embedded database credentials in shared source or public project snapshots.

## 12. Project types and application templates

- [ ] Console application.
- [ ] Library/package project.
- [ ] Test project.
- [ ] Script/playground project with defined entry semantics.
- [ ] Web application/API project only after AETHER server/runtime exists.
- [ ] MVC-style template only if AETHER web framework defines model/view/controller contracts.
- [ ] GUI/graphics template only after a supported graphics runtime exists.
- [ ] Database-backed sample project.
- [ ] Each template includes source, manifest, tests, documentation and runnable acceptance test.
- [ ] Project type selector must reflect actual implemented capabilities.

## 13. Save, share, embed and access control

- [ ] Local save and autosave.
- [ ] Authenticated cloud save and project folders.
- [ ] Save as, rename, fork and duplicate.
- [ ] Version history, restore snapshot and compare versions.
- [ ] Share project as live link or immutable snapshot.
- [ ] Public, unlisted and private access levels enforced by backend authorization.
- [ ] Read-only and editable share links with revocation/expiry options.
- [ ] Share source or entire project; choose included files and assets.
- [ ] Embed AETHER playground using sandboxed iframe/widget.
- [ ] Embed options: width, height, theme, source visibility, run/check permissions and allowed origins.
- [ ] Copy share link, embed snippet and project reference.
- [ ] Share through external system share sheet/email/social links without requiring integrations to run code.
- [ ] Fork public examples while preserving author/source attribution.
- [ ] Access-control audit and clear indication of who can view/edit/run.
- [ ] Never label local browser storage as cloud save or imply private storage without server enforcement.

## 14. Collaboration and community

- [ ] Invite collaborators by secure project link or account.
- [ ] Real-time collaborative editing and presence indicators.
- [ ] Conflict handling, offline/reconnect behavior and edit attribution.
- [ ] Roles: owner, editor, reviewer and viewer.
- [ ] Chat and project discussion.
- [ ] Optional audio/video collaboration only with explicit permission and supported infrastructure.
- [ ] Comments/annotations on code and review threads.
- [ ] Public AETHER example gallery.
- [ ] Search examples by title, author, tag, package, project type and AETHER edition.
- [ ] Sort by relevance, popularity, recent creation and modification.
- [ ] Author profile and published project listing.
- [ ] Package/publisher profile and usage statistics.
- [ ] Report/flag abusive or malicious public content and moderation workflow.
- [ ] No collaboration UI without real synchronization and permission enforcement.

## 15. Performance and execution telemetry

- [ ] Compile duration measured by the actual build process.
- [ ] Execute duration measured by the actual runtime.
- [ ] Peak memory and CPU only when accurately measurable in the execution environment.
- [ ] Cache-hit/cache-miss information.
- [ ] Program exit status and resource-limit termination reason.
- [ ] Historical run comparison with same source, dependency lock and target.
- [ ] Benchmark mode separated from normal execution.
- [ ] Reproducible benchmark harness comparing AETHER with Rust/C++ only when semantically equivalent workloads and native builds exist.
- [ ] Never promise Rust-level speed without measured, published evidence.
- [ ] Never invent CPU, memory, compile or execution numbers.

## 16. Browser graphics and visual output

- [ ] Separate display/viewer for programs using supported graphics APIs.
- [ ] Canvas/WebGPU/WebGL output only through an explicit AETHER graphics runtime.
- [ ] Resize, fullscreen, aspect-ratio and device-pixel-ratio handling.
- [ ] Capture screenshot/export when permitted.
- [ ] Isolated graphics context per run.
- [ ] Clear fallback message when graphics runtime or device feature is unsupported.
- [ ] No claim that arbitrary desktop GUI applications can run inside the browser.

## 17. Learning, classroom and assessment module

These are OnlineGDB classroom capabilities mapped to AETHER-only education workflows. They are a separate product module and require accounts, backend storage and authorization.

- [ ] Teacher/trainer and student roles.
- [ ] Create, rename, clone, archive, restore, share and delete classrooms.
- [ ] Invite students and co-teachers through scoped invitations.
- [ ] Teacher permissions for viewing students, assignments, submissions and evaluations.
- [ ] Create assignment with title, instructions, due date, AETHER edition, starter project and attachments.
- [ ] Assignment drafts, preview, edit, publish and unpublish.
- [ ] Test cases, hidden tests, grading rules and automatic evaluation.
- [ ] Late submission policy, attempt limits and resubmission policy.
- [ ] Editor restrictions, allowed resources and optional access code.
- [ ] Student assignment list and submission status.
- [ ] Submission upload/submit, timestamp and version history.
- [ ] Teacher queues: not submitted, pending evaluation and completed.
- [ ] Review source, test results, files and execution diagnostics.
- [ ] Accept/mark done or reject with feedback and resubmission.
- [ ] Grade/score and feedback.
- [ ] Student report across assignments with grades and timestamps.
- [ ] Shift due dates in bulk.
- [ ] Export/import assignment as versioned JSON and PDF.
- [ ] Assignment/classroom analytics and audit trail.
- [ ] Academic integrity controls designed transparently; do not claim perfect plagiarism detection.
- [ ] Securely isolate student code and hidden tests from other students.

## 18. Accounts, identity and product support

- [ ] Account registration, login, logout and password reset.
- [ ] Verified email and account recovery.
- [ ] Profile, display name, avatar and published projects.
- [ ] Session/device management and security settings.
- [ ] Remember-me behavior only with secure session handling.
- [ ] Account deletion and data export.
- [ ] Documentation, help center, release notes and roadmap.
- [ ] Report a bug and submit diagnostics with user consent.
- [ ] Optional browser extension only if it adds a concrete AETHER workflow such as opening/importing AETHER projects; not required for the core web IDE.

## 19. Security, privacy and reliability requirements

- [ ] User source, project archives, package metadata and shared links are untrusted.
- [ ] Never execute user source in the IDE page's main JavaScript context.
- [ ] Use isolated workers/containers/processes appropriate to the backend and threat model.
- [ ] Enforce CPU/time, memory, instruction, output, file and package quotas.
- [ ] Deny network and host filesystem access by default.
- [ ] Validate project archive paths; prevent traversal, symlink escapes and decompression bombs.
- [ ] Escape source, diagnostics and user content in rendered UI.
- [ ] CSRF, XSS, authentication, authorization and rate-limit protections for cloud services.
- [ ] Secrets never appear in source snapshots, logs or public share links.
- [ ] Package signature/integrity verification and dependency provenance.
- [ ] Backups, recovery, schema migration and data-retention policy.
- [ ] Clear privacy settings and revocable sharing permissions.
- [ ] Security tests for hostile source, infinite loops, recursion, memory exhaustion and malicious packages.

## 20. Implementation truth and current baseline

At the time this catalog was authored, the repository has:
- CodeMirror 6 editor integration and AETHER syntax highlighting.
- A WebAssembly compiler front end with `lex`, `parse`, `check` and `ir` commands.
- Single-file source editing, localStorage save for one file, source-only URL sharing and source upload/export.
- xterm.js interface backed by a limited in-browser virtual workspace.
- A Web workflow intended to syntax-check browser modules, build the WebAssembly compiler and deploy GitHub Pages.

The repository does **not** yet have:
- Executable AETHER programs or a native backend.
- A true AETHER runtime, interactive stdin, or program stdout/stderr.
- A real debugger, breakpoints or variable inspection.
- A complete multi-file project system or IndexedDB persistence.
- A real OS shell/PTY.
- A package registry/resolver, complete standard library or installable SDK.
- Cloud accounts, cloud project storage, real collaboration, classroom or assignment services.
- A production web/MVC/database/graphics runtime.
- Verified native performance measurements.

## 21. Acceptance policy

A feature is considered Done only when all relevant conditions hold:
1. The user-facing workflow is implemented end to end.
2. The underlying AETHER/compiler/runtime/backend capability exists.
3. Unit and integration tests cover normal, boundary and failure cases.
4. Security and resource limits are tested where relevant.
5. Mobile and desktop layouts are verified.
6. Documentation describes actual behavior and limitations.
7. CI passes on the commit containing the implementation.
8. The feature is not represented as complete if a required backend or service is missing.

A visual control, mock output, local-only state, design document or placeholder panel is not implementation.
