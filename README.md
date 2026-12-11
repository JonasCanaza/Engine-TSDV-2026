# Canaza_Laure_Engine

Modular 2D game engine developed in **C++** on **OpenGL 3.3 Core**, compiled as a dynamic library (`ENGINE_API`). It implements a programmable rendering pipeline with support for custom user-authored shaders, quaternion-based entity transformations, *sprite sheet* animations, multi-layer Tiled (`.tmx`) tilemaps, state-based input management, and both AABB and $O(1)$ grid-based collision detection.

---

## Key Features

- **Rendering Pipeline (OpenGL 3.3 Core):** Buffer management (`VAO`, `VBO`, and `EBO`) with an interleaved vertex layout (`vec3` position, `vec4` RGBA color, `vec2` UV coordinates), 2D orthographic projection, and transparency support via *Alpha Blending* (`GL_SRC_ALPHA`, `GL_ONE_MINUS_SRC_ALPHA`).
- **Custom Shaders & Materials:** Dynamic compilation and linking of GLSL *Vertex* and *Fragment Shaders*, *uniform* location caching (`model`, `view`, `projection`), and support for user-written shaders loaded from external files or source strings through shared or entity-owned `Material` instances.
- **Tiled (`.tmx`) Tilemaps & Grid Collision:** Parsing of multi-layer `.tmx` maps via **TinyXML2** (CSV layer data, tilesets, and custom tile properties), automatic tileset UV slicing, and $O(1)$ spatial grid-based collision detection.
- **Textures & Mipmapping:** Image loading in `RGB`, `RGBA`, `RED`, and `ALPHA` formats via `stb_image`, featuring automatic mipmap generation (`glGenerateMipmap`), trilinear filtering (`GL_LINEAR_MIPMAP_LINEAR`), and memory alignment handling (`GL_UNPACK_ALIGNMENT`).
- **2D Sprite Sheet Animation:** Frame slicing via normalized UV coordinates (`UVFrame`), cycle duration timing with delta-time remainder preservation, and dynamic runtime `VBO` updates.
- **Entity & Transform System (TRS):** `Entity` -> `Entity2D` -> `Shape` / `Sprite` / `Tile` hierarchy with global transformation matrices, quaternion rotations (`glm::quat`), and automatic bounding volume recalculation.
- **AABB Collision Detection:** Axis-aligned bounding box overlap evaluation with penetration vector calculation (`intersection`) and impact side resolution (`Top`, `Bottom`, `Left`, `Right`).
- **Input System:** Keyboard mapping over GLFW with per-frame state transition detection (`KeyPressed`, `KeyDown`, `JustReleased`, `KeyUp`).

---

## Module Architecture

| Module / Namespace | Responsibility |
| :--- | :--- |
| **`Window`** | Creation and management of the GLFW window, OpenGL context, and buffer swapping (*double buffering*). |
| **`Renderer`** | GLEW initialization, creation/destruction of models and textures, dynamic VBO updates, and *draw call* execution (`DrawShape`, `DrawSprite`). |
| **`ShaderProgram` / `Material`** | Encapsulation of GLSL shader programs, loading of custom user-written shaders from files, and management of default, custom, and shared materials. |
| **`Entity` / `Entity2D`** | Base classes managing color state, TRS transformations (`Translate`, `Rotate`, `Scale`), matrix updates, material ownership, and AABB calculation. |
| **`Shape` / `Shapes`** | 2D geometric primitives (such as `Triangle`) rendered using per-vertex colors or custom shaders. |
| **`Sprite`** | Textured quad entity supporting color tinting, custom UV regions, custom shaders, and frame-based animations. |
| **`Tilemap` / `Tile`** | `.tmx` map importer and renderer supporting multiple tile layers, custom tile properties, and $O(1)$ grid-based collision queries. |
| **`TextureImporter`** | Image file decoding from disk with `stb_image` and GPU texture upload through the `Renderer`. |
| **`Animation` / `UVFrame`** | Management of normalized UV frame sequences, playback timers, and animation cycle resets. |
| **`CollisionManager`** | AABB collision queries between entities (boolean overlap, penetration depth, and collision side detection). |
| **`Input`** | Keyboard polling decoupled from GLFW using custom engine enumerations (`EngineInput` and `EngineInputState`). |
| **`Exceptions`** | Error handling for GLEW initialization and shader compilation/linking failures. |

---

## Dependencies & Technologies

- **Language:** C++ (Visual Studio 2022 / MSVC)
- **Graphics API:** OpenGL 3.3 Core
- **Window & Input Management:** [GLFW](https://www.glfw.org/)
- **OpenGL Extension Loading:** [GLEW](http://glew.sourceforge.net/)
- **Vector & Matrix Math:** [GLM](https://github.com/g-truc/glm)
- **Image Loading:** [stb_image](https://github.com/nothings/stb)
- **XML / TMX Parsing:** [TinyXML2](https://github.com/leethomason/tinyxml2)

---

## Usage

The repository includes a sample application located in the `Exe` folder.

---

## Building

1. Clone the repository on a **Windows** environment with **Visual Studio 2022**.
2. Ensure the include paths and static/dynamic libraries for **GLFW**, **GLEW**, **GLM**, **stb_image**, and **TinyXML2** are properly linked in the project properties.
3. Build the solution in **Debug** or **Release** (`x64`) configuration to generate the engine DLL along with its associated `.lib` file and link it to the game executable project.

---

## Author

Developed by **Agustín Laure** — Video Game Programming with Engines (Image Campus).
