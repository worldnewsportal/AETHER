# AETHER SDK

Status: **SDK foundation / design preview**. This directory establishes the first project layout and manifest contract. It is not yet a complete installable SDK or production standard library.

## Included

- `manifest-spec.md`: initial `aether.toml` package manifest contract.
- `templates/console/`: minimal project layout and source entry point.
- `stdlib/README.md`: standard-library module boundaries and implementation policy.

## Planned SDK distribution

The eventual SDK will ship a versioned compiler, project/package commands, standard-library source and prebuilt artifacts per supported target, formatter, language server, debugger integration, build profiles, target descriptions, documentation and reproducible toolchain metadata.

## Current limitations

The compiler currently accepts only `lex`, `parse`, `check` and `ir`. It does not yet implement imports, package resolution, project builds, native linking, a runtime or the standard-library APIs described as future modules. The browser terminal invokes only the real compiler stages that exist; its file commands operate on the browser editor buffer and are not a host shell.

Do not publish packages or claim target support until package resolution, compatibility rules, signatures, tests and target-specific builds are implemented.
