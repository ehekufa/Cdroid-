# Cdroid

A native C/C++ toolkit inspired by AndroidX: familiar Android-style UI concepts, without requiring the Android runtime.

> Cdroid is an independent reimplementation. It is not affiliated with Google or the AndroidX project, and does not copy AndroidX source code.

## Current scope

The first milestone is a small, portable foundation for Android-like UI APIs:

- C++ `View` base class with visibility, measurement, layout bounds, and invalidation.
- C-compatible opaque handles and functions for embedding from C.
- Pointer down/move/up/cancel dispatch with hover/pressed state and click callbacks.
- A vertical `ScrollView` with clipping, wheel deltas, and touch/mouse drag scrolling.
- Non-owning vertical/horizontal `LinearLayout` containers with padding and gap.
- TrueType text rendering through vendored `stb_truetype`, including UTF-8/Cyrillic, via `Canvas::draw_text` and `TextView`.
- Renderer-neutral `Canvas` API and deterministic CPU `SoftwareCanvas` with RGBA pixels, rectangle fills, and nested clipping.
- Optional SDL2 adapter (`-DCDROID_BUILD_SDL=ON`) and demo window. SDL remains outside the core library; install SDL2 development files to build this target.

This is intentionally a foundation, not a claim to port the entire AndroidX monorepo. AndroidX contains many independently maintained libraries; Cdroid will grow module-by-module.

The Android project is in `android/` and packages the native C++ demo as a NativeActivity APK (no Java/Kotlin app code, JNI, or SDL dependency). With Android SDK, NDK, and Gradle installed, build it with `gradle -p android assembleDebug`; CI also publishes the APK as a 14-day workflow artifact.

The SDL2 CI job also publishes the Linux demo executable as a 14-day workflow artifact. The optional SDL2 demo is interactive: click **Tap me** to update the counter and switch between light and dark Material-inspired themes. It tries common Linux and Android font paths; pass a font file as the first argument if needed:

```sh
cmake -S . -B build -DCDROID_BUILD_SDL=ON
cmake --build build
./build/cdroid_sdl_demo /path/to/font.ttf
```

## Build and test

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Requires CMake 3.16+ and a C++17 compiler.

## Example (C++)

```cpp
#include <cdroid/view.hpp>

cdroid::View view;
view.measure({cdroid::MeasureMode::Exactly, 320},
             {cdroid::MeasureMode::AtMost, 240});
view.layout(0, 0, view.measured_width(), view.measured_height());
```

## Project direction

Planned layers: core UI primitives → layout/widgets → rendering/backend adapters → compatibility and utility libraries. Public APIs should be small, documented, and usable from both C++ and C. Contributions should keep platform-specific code behind adapters.
