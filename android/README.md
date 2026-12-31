# AETHER Native Android Studio
The primary Android UI is native Kotlin/Android views. It does not use WebView or GitHub Pages as its application interface.
The Android build compiles the current AETHER C++23 compiler front-end sources with the Android NDK into a device-native shared library. Kotlin calls it through JNI. The app exposes the existing `lex`, `parse`, `check` and `ir` stages.
This is not yet a complete compiler: native executable generation, program execution, debugger, generics, full ownership/borrow checking and the standard library remain future work. The first milestone stores a single `main.ae` file in app-private storage. Multi-file projects, diagnostics navigation, completion and richer project tooling remain future milestones.
The Termux action requests a separate interactive Termux session through its RUN_COMMAND service. Install Termux from a trusted source, launch it once and enable `allow-external-apps = true` in `$PREFIX/etc/termux.properties`. Android may also require granting the RUN_COMMAND permission to AETHER.
Build with Android SDK 35, NDK 27.2.12479018 and CMake 3.22.1 using `gradle assembleDebug`.
