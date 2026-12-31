# AETHER Studio Project Workspace

## Delivered foundation

- Versioned project schema (version 1).
- Safe normalized relative paths; traversal, absolute paths, malformed segments and backslashes are rejected.
- Multi-file source model with directory nodes derived from paths.
- File and folder rename/move, recursive deletion and active-file repair.
- UTF-8 validation and explicit limits: 500 files, 2 MiB per file, 10 MiB total source.
- Portable JSON project export/import with validation.
- IndexedDB adapter for durable browser-local persistence.

## Storage and security

IndexedDB is scoped to the browser origin. It is not cloud sync, account storage or a remote project service. Browser storage can be evicted or cleared. Projects store text source only; binary assets and package caches need a separate quota-aware store.

Project paths are logical paths, not host filesystem paths. This module does not access arbitrary host files.

## Verification

Run: node --test tests/web/*.test.mjs

The suite covers project validation, path traversal, collisions, nested directories, updates, folder rename, recursive deletion, serialization/import and resource limits.

## Explicit boundaries

This module is not a native filesystem, cloud sync, collaboration backend, package manager, compiler runtime or debugger. The IndexedDB adapter is local persistence only.
