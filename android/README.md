# AETHER Studio for Android

AETHER Studio is a native Android application. The UI is written in Kotlin and the compiler frontend is built from the repository's C++23 sources with the Android NDK. It does not use WebView.

## Android build

Requirements: Android SDK 35, NDK 27.2.12479018, CMake 3.22.1, JDK 17, Gradle 8.9, Android Gradle Plugin 8.7.3, and Kotlin Android plugin 2.0.21.

Build from this directory with:

    gradle --no-daemon clean assembleDebug

The APK is written to app/build/outputs/apk/debug/app-debug.apk.

CI verifies the APK signature and checks for the compiled Kotlin DEX and AArch64 native compiler library. Debug artifacts are signed with the standard debug key. They are development builds, not Play Store releases.

## Editor features

- Native Kotlin Android UI; no embedded browser.
- Syntax coloring for AETHER keywords, types, strings, numbers and comments.
- Line-number gutter, automatic indentation, Tab indentation and line comments.
- Multiple projects and .ae source files in an app-private workspace.
- Create/open/save source files.
- Find, replace, import and export through Android's document picker.
- Compiler frontend actions: lexer, AST, semantic check and AIR output.
- Background compiler execution so compiler work does not block the UI.
- Crash report capture with an in-app diagnostics and share screen.

## Compiler boundary

The app invokes the actual AETHER C++23 compiler frontend through JNI. Supported stages are lex, parse, check and ir. Native executable generation, a runtime, debugger, full borrow checker and standard library are not yet complete. The editor does not claim those features exist.

## Play Protect and signing

CI debug builds use Android's debug signing configuration. Play Protect may warn about sideloaded or unfamiliar apps. An icon or build-script change cannot guarantee that such a warning disappears. Do not disable Play Protect to install a build.

A trusted production release requires a stable release signing key, reproducible release artifacts and independent security review. The release workflow expects the repository secrets AETHER_KEYSTORE_BASE64, AETHER_KEYSTORE_PASSWORD, AETHER_KEY_ALIAS and AETHER_KEY_PASSWORD. Without them it intentionally does not publish an unsigned or debug APK as a production release.
