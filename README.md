# Maxwell

Maxwell is a modular rendering and game engine written in C on top of Vulkan. It provides a thin GPU abstraction, a Vulkan rendering pipeline, GLFW windowing and input, an Entity Component System (ECS) powered by [flecs](https://github.com/SanderMertens/flecs), and glTF/GLB asset loading, alongside an interactive `sandbox` application.

## Features

- **Vulkan GPU Abstraction (`gpu`)**: Manages Vulkan instances, physical and logical devices, queues, and command buffers.
- **Vulkan Renderer (`renderer`)**: Implements surfaces, swapchains, graphics pipelines, shaders, synchronization objects, render queues, draw commands, push constants, vertex/index buffers, and mesh resources.
- **ECS & Engine Layer (`engine`)**: Built on `flecs` with components for position, rotation, velocity, camera, and mesh rendering, plus velocity solving, timing, input APIs, and component builders.
- **Asset Loading**: Supports loading `.glb` models via `mw_load_glb`.
- **Platform Layer (`platform`)**: Abstracts windowing and input over GLFW, including keyboard state, mouse delta tracking, and cursor locking.
- **Core Utilities (`core`)**: Lightweight file I/O helpers.
- **Interactive Sandbox (`sandbox`)**: Example 1920×1080 application featuring a first-person camera controller with mouse look, movement, gravity/jumping, and `ABeautifulGame.glb`.

## Project Structure

```text
maxwell/
├── maxwell/            # Engine library (interface target + static modules)
│   ├── cglm/           # Git submodule — C math library
│   ├── core/           # Core utilities (file I/O)
│   ├── engine/         # Context, assets, ECS, engine renderer, public API
│   ├── flecs/          # Git submodule — Entity Component System
│   ├── glfw/           # Git submodule — Windowing and input
│   ├── gpu/            # Vulkan GPU abstraction layer
│   ├── platform/       # Platform and GLFW shell layer
│   ├── renderer/       # Vulkan rendering pipeline and GPU resources
│   ├── CMakeLists.txt
│   └── maxwell.h       # Umbrella header
├── sandbox/            # Example application
│   ├── assets/
│   │   ├── models/     # Includes ABeautifulGame.glb
│   │   └── shaders/
│   ├── CMakeLists.txt
│   └── main.c          # Sandbox entry point
├── .gitignore
├── .gitmodules
└── CMakeLists.txt
```

## Module Overview

| Module | Type | Responsibility | Key Dependencies |
| :--- | :--- | :--- | :--- |
| `core` | Static library | File I/O helpers (`mw_file.c`) | — |
| `gpu` | Static library | Vulkan instance, physical/logical device, queues, commands | `Vulkan::Vulkan`, `core` |
| `platform` | Static library | Platform abstraction and GLFW shell | `core`, `glfw` |
| `renderer` | Static library | Swapchain, surface, pipelines, shaders, sync, buffers, meshes, render queue | `Vulkan::Vulkan`, `core`, `cglm`, `gpu` |
| `engine` | Static library | Context, asset loading, ECS, mesh renderer, velocity solver, input, time | `core`, `platform`, `renderer`, `cglm`, `flecs_static` |
| `maxwell` | Interface target | Umbrella target exposing `maxwell.h`, `engine`, `platform`, and `cglm` | `engine`, `platform`, `cglm` |

## Prerequisites

- **Git** (with submodule support)
- **CMake** ≥ 3.15
- **Vulkan SDK** (discovered via `find_package(Vulkan REQUIRED)`)
- **C/C++ Compiler** (modules are written in C; the top-level `CMakeLists.txt` declares `CXX` while `maxwell` and `sandbox` declare `C`, and debug builds pass `-g -fno-omit-frame-pointer`)

### Bundled Git Submodules

| Submodule | Path | Repository |
| :--- | :--- | :--- |
| `cglm` | `maxwell/cglm` | [recp/cglm](https://github.com/recp/cglm.git) |
| `glfw` | `maxwell/glfw` | [glfw/glfw](https://github.com/glfw/glfw.git) |
| `flecs` | `maxwell/flecs` | [SanderMertens/flecs](https://github.com/SanderMertens/flecs.git) |

## Getting Started

### 1. Clone the repository with submodules

```bash
git clone --recursive https://github.com/itzdevi/maxwell.git
cd maxwell
```

If you already cloned without `--recursive`, initialize the submodules manually:

```bash
git submodule update --init --recursive
```

### 2. Configure and build

```bash
cmake -B build
cmake --build build
```

The build defaults to `Debug` (with `-g -fno-omit-frame-pointer`). To configure a release build instead:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### 3. Run the sandbox

Run the compiled executable from the **repository root**:

```bash
./build/sandbox/sandbox
```

> **Note on asset paths:** A post-build step copies `sandbox/assets` alongside the compiled `sandbox` binary for `exec_relative_assets_path = "assets/"`. However, `sandbox/main.c` currently loads `"sandbox/assets/models/ABeautifulGame.glb"`, so launching from the repository root ensures the model resolves properly.

## Sandbox Controls

The sandbox registers a `camera_controller` ECS system with the cursor locked (`MW_CURSOR_LOCKED`):

| Input | Action |
| :--- | :--- |
| **Mouse** | Look around (pitch clamped to `[-90°, 90°]`) |
| **W / A / S / D** | Move forward, left, backward, right |
| **Space** | Jump (gravity `9.81`, floor plane at `y = -0.4`) |

## Using Maxwell in Your Project

Add the `maxwell` subdirectory in your `CMakeLists.txt` and link against the `maxwell` interface target:

```cmake
add_subdirectory(maxwell)
target_link_libraries(your_app PRIVATE maxwell)
```

Include the umbrella header in your C source files:

```c
#include <maxwell.h>
```

`maxwell.h` pulls in `cglm/cglm.h`, `cglm/euler.h`, `mw_engine.h`, and `mw_platform_defs.h`.

## License

No `LICENSE` file is currently included in this repository. All rights are reserved by the author unless a license is added.
