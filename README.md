# Ember Engine

![CI](https://github.com/johnnygamedev/Ember-Engine/actions/workflows/ci.yml/badge.svg)

A C++20 3D graphics and physics engine built from scratch on **OpenGL 4.1 core**, with a custom
rigid-body physics solver, Lua scripting, unit tests and CI on Windows, macOS and Linux.

> Work in progress. Current milestone: **M0, project skeleton** (build system, CI, first tests, OpenGL window).

## Building

You need **CMake 3.25+**, **Ninja** and a C++20 compiler (MSVC 2022+, Clang 16+/Xcode 15+, or GCC 13+).
Dependencies (GLFW, GoogleTest) are downloaded automatically by CMake.

```sh
cmake --preset dev            # configure (Debug)
cmake --build --preset dev    # build
ctest --preset dev            # run unit tests
```

Then run the sandbox (Esc closes it):

| Platform | Path |
|----------|------|
| Windows  | `build\dev\apps\sandbox\ember_sandbox.exe` |
| macOS / Linux | `./build/dev/apps/sandbox/ember_sandbox` |

**Windows:** run the commands from a *Developer PowerShell for Visual Studio* (it puts MSVC, CMake and
Ninja on your PATH), or open the folder in Visual Studio with *File > Open > Folder* and pick the
`dev` preset.
**macOS:** `cmake --preset xcode` generates an Xcode project in `build/xcode`.

Other presets: `release`, and `asan` (AddressSanitizer + UndefinedBehaviorSanitizer, Linux/macOS).

## Layout

```
engine/core      math, logging, memory (no dependencies)
engine/gfx       thin OpenGL layer            (planned)
engine/renderer  scene rendering              (planned)
engine/physics   rigid-body physics           (planned)
engine/scripting Lua bindings                 (planned)
apps/sandbox     demo application
tests/           GoogleTest suites, one per module
third_party/glad OpenGL 4.1 core loader generated with glad 2
```

## License

MIT, see [LICENSE](LICENSE).
