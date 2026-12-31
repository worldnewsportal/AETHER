# AETHER package manifest specification (draft)

**Status:** Draft contract for SDK design. Not accepted by the current compiler or package manager.

## File and encoding

- File name: `aether.toml`
- Encoding: UTF-8.
- One package per manifest.
- Unknown keys should be rejected by stable manifest validation once implemented.
- Version strings use SemVer 2.0.0 syntax.

## Sections

### `[package]` (required)

| Key | Type | Rule |
|---|---|---|
| `name` | string | Required; lowercase ASCII package identifier, digits and hyphens; must begin with a letter |
| `version` | string | Required; SemVer 2.0.0 |
| `edition` | string | Required language edition identifier |
| `description` | string | Optional short description |

### `[application]` (optional)

| Key | Type | Rule |
|---|---|---|
| `entry` | path string | Relative path to the application entry source; default planned as `src/main.ae` |

### `[build]` (optional)

| Key | Type | Rule |
|---|---|---|
| `profile` | string | One of `debug` or `release` |

### `[dependencies]` (optional)

Each key is a package identifier and each value is a version requirement. The exact resolver, registry trust model, lockfile format and checksum policy are not implemented yet and must be specified before dependencies are fetched.

## Planned SDK commands

- `aether new <name>`: create a project from a versioned template.
- `aether check`: parse and validate the project and source files.
- `aether build --profile debug|release`: compile a project for a selected target.
- `aether run`: build and run where a supported runtime exists.
- `aether fmt`: format source files.
- `aether add <package> <version>`: add a pinned dependency.
- `aether update`: resolve updates and update the lockfile.
- `aether targets`: list actually supported compiler targets.

These are planned interfaces, not currently available commands. The bootstrap compiler currently supports only `lex`, `parse`, `check` and `ir`.
