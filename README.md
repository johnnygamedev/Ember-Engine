# Ember Engine

![CI](https://github.com/johnnygamedev/Ember-Engine/actions/workflows/ci.yml/badge.svg)

My 3D graphics and physics engine, written from scratch in C++20 on top of OpenGL 4.1. Right now it opens a window and draws a spinning cube using my own vector and matrix code.

The long-term plan is a proper renderer, a 3D rigid-body physics solver and Lua scripting, all covered by unit tests. None of those three are built yet, see the [todo list](#todo).

![spinning cube](docs/images/spinning-cube.gif)

*First 3D object on screen, 30 Dec 2026. 8 corners, 12 triangles, one colour per corner blended across the faces. The move, turn and camera matrices are all from [`transform.h`](engine/core/include/ember/core/math/transform.h).*

## Why

I'd already made a [2D physics engine](https://github.com/johnnygamedev/2D-Physics-Engine) and started a [software renderer](https://github.com/johnnygamedev/Software3DRenderer), and I wanted to bring the two ideas together in 3D. I'm writing the maths myself instead of using a library, so I understand what each matrix does. I use Claude for debugging and for help with the newer parts as I work through them.

## Built with

- C++20 and CMake presets
- OpenGL 4.1 core, the newest version macOS supports
- [GLFW](https://www.glfw.org/) for the window and input, [glad](https://github.com/Dav1dde/glad) to load OpenGL
- [GoogleTest](https://github.com/google/googletest) for unit tests
- GitHub Actions, set up to build and test on Windows, macOS and Linux

## How it fits together

```
cube corners (position + colour)      time
   |                                   |
   |                                   v
   |            model       spin the cube       rotationY * rotationX
   |            view        place the camera    lookAt
   |            projection  add depth           perspective
   |                                   |
   v                                   v
vertex buffer  ------------>  vertex shader  (projection * view * model * corner)
                                       |
                                       v
                              fragment shader  ->  window
```

## What's in here

- [`engine/core/`](engine/core/) - the engine library so far: `Vec3`, `Vec4`, `Mat4`, transforms and logging
- [`apps/sandbox/`](apps/sandbox/) - the demo app that draws the cube
- [`tests/core/`](tests/core/) - 22 unit tests for the maths
- [`.github/workflows/ci.yml`](.github/workflows/ci.yml) - builds, tests, checks for memory errors and checks formatting on every push to main
- [`cmake/`](cmake/) - compiler warnings, sanitizers and dependencies
- [`third_party/glad/`](third_party/glad/) - generated OpenGL loader, not my code
- `engine/gfx`, `engine/renderer`, `engine/physics`, `engine/platform`, `engine/scripting` - empty for now, these are the planned parts

## Running it

You need CMake 3.25+, Ninja and a C++20 compiler. CMake downloads GLFW and GoogleTest for you.

```sh
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

Then start the sandbox (Esc closes it):

```sh
build\dev\apps\sandbox\ember_sandbox.exe      # Windows
./build/dev/apps/sandbox/ember_sandbox        # macOS / Linux
```

On Windows, run these from a Developer PowerShell for Visual Studio, or open the folder in Visual Studio and pick the `dev` preset. On a Mac, `cmake --preset xcode` makes an Xcode project.

## Todo

- [x] project setup, CI and an OpenGL window
- [x] vectors and matrices
- [x] move, scale, rotate, perspective and camera
- [x] spinning cube
- [ ] lighting
- [ ] quaternions
- [ ] renderer layer
- [ ] 3D rigid-body physics
- [ ] Lua scripting
- [ ] Metal backend (maybe, once the rest works)

## License

MIT, see [LICENSE](LICENSE).
