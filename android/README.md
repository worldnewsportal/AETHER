# AETHER Studio for Android

This is a native Android host for AETHER Studio. It opens the published Studio in a WebView and provides an explicit button to start a real interactive Termux session.

## Important boundaries

- The APK is an Android application shell, not a native AETHER compiler yet.
- The Studio content currently loads from GitHub Pages and therefore needs an internet connection.
- The Termux button starts Termux's documented `RUN_COMMAND` service. Termux remains a separately installed app; AETHER does not bundle or impersonate its shell.
- The current compiler CLI supports `lex`, `parse`, `check` and `ir`. It does not execute AETHER programs or produce native executables yet.

## Termux setup

Install Termux from a trusted source such as F-Droid or the official Termux GitHub releases. Open Termux once, then edit `$PREFIX/etc/termux.properties` and set:

```properties
allow-external-apps = true
```

Restart Termux. Android/Termux may also require granting AETHER Studio the `com.termux.permission.RUN_COMMAND` permission.

In Termux, bootstrap the native compiler:

```sh
pkg update
pkg install git cmake ninja clang
git clone https://github.com/worldnewsportal/AETHER.git
cd AETHER
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
```

Use the current compiler stages:

```sh
./build/aether lex examples/hello.ae
./build/aether parse examples/hello.ae
./build/aether check examples/hello.ae
./build/aether ir examples/hello.ae
```

The APK only opens an interactive Termux shell. It does not pass arbitrary web-page text to a shell, and it does not silently execute commands.
