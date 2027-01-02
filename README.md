# Nicken Engine

A small 2D game engine written in C with [raylib](https://www.raylib.com/), where gameplay is scripted in [LuaJIT](https://luajit.org/).

**Current Release:** v0.4.9.1 Bindos Update — see [CHANGELOG.md](CHANGELOG.md) for details.

---

## Prerequisites

> **Note:** You only need these if you are building the engine from source. Users running prebuilt binaries or exported games do not need any compiler, Git, or extra DLLs (dependencies are statically linked; only standard system/OpenGL drivers are required).

### Common (All Platforms)
- **CMake** 3.15+ (3.21+ if using `CMakePresets.json`)
- **Git** (needed on first configure to fetch LuaJIT, raylib, and raygui)
- A **C11** compiler

### Linux (Ubuntu / Debian)
```bash
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```
*(Optional: install `mingw-w64` if you want to cross-compile Windows `.exe` binaries using the `win-cross` preset.)*

### Windows (MSVC)
- **Visual Studio 2022** (or Build Tools) with the **Desktop development with C++** workload
- **CMake** 3.21+ (included with Visual Studio or installed in `PATH`)
- **Git for Windows**

---

## Building from Source

The project uses CMake presets to build both the dev/editor executable (`engine`) and the standalone export runtime (`nicken_runtime`).

### Linux
```bash
# Release build
cmake --preset linux-release
cmake --build --preset linux-release

# Debug build (for development)
cmake --preset linux-debug
cmake --build --preset linux-debug
```
Outputs are placed in `build/linux-release/` (or `build/linux-debug/`).

### Windows (MSVC)
Open the folder in Visual Studio or run from the **x64 Native Tools Command Prompt for VS 2022**:
```powershell
cmake --preset windows-msvc
cmake --build --preset msvc-release   # or msvc-debug
```
Outputs are placed in `build/windows-msvc/Release/` (or `Debug/`).

### Cross-Compile Windows from Linux (MinGW-w64)
```bash
cmake --preset win-cross
cmake --build --preset win-cross
```

> **Tip:** To build only one target, append `--target engine` or `--target nicken_runtime` to the `cmake --build` command.

---

## Getting Started

Make sure you have completed [Prerequisites](#prerequisites) and [Building from Source](#building-from-source) (or downloaded a prebuilt binary).

### 1. Initialize Project Config
Run:
```bash
./engine init
```
*(On Windows, use `.\engine.exe init`.)*

This creates a `configs/` folder containing:
- A `.nik` engine configuration file (window size, target FPS, keybindings file)
- `keys.json` with default keybindings

You can edit both files to match your game.

### 2. Create Your First Script
Create a `main.lua` file in your project directory:
```lua
function Init()
    -- Called once when the game starts (optional)
end

function Update(dt)
    -- Called every frame
    print("Hello world")
end
```

Run it with:
```bash
./engine run main.lua
```
You should see `Hello world` printed in the terminal on every frame.
(See the examples folder in github repo to see the example game).

---
### 3. TileMaps
To use tile maps. you have to use the Tiled2d program. It is free and opensource. 
After you create your map, export the map as tmj file, and check the `include the tile set in tmj`.
Then, you can run the command
```bash
./engine cook tilemap.tmj
```  
where the `tilemap.tmj` is you tmj file. In the end you will have a .bin file, that you will use to load the map in game.
To add collisions to the map, you have to add a custome property in the tiles you want to have collisions. The properity is a bool named `solid` (Be carfull, it has to be that name or the engine will not understand it).
**IMPORTANT:** only one layer is supported in this version of the engine. 

## Exporting a Game

Because gameplay runs in LuaJIT, exporting a game requires **no C compilation**. Copy the release `nicken_runtime` binary (renamed to your game's name) and place your project files next to it:

```text
MyGame/
├── MyGame.exe        # Renamed nicken_runtime.exe (or nicken_runtime on Linux)
├── shapes.fs
├── main.lua
├── configs/
│   ├── init.nik
│   └── keys.json
├── assets/           # Sprites, tilesets, maps, etc.
└── scripts/          # Only runtime scripts required by main.lua
```

- On launch, `nicken_runtime` automatically sets its working directory to the executable's folder and loads `main.lua`.
- On Windows, the runtime builds without a console window.
- Keep asset paths in Lua relative to the game folder (e.g., `assets/sprite.png`).

---

## Editor

The built-in editor is currently **under development**. Launch it with:
```bash
./engine editor
```

---

## Engine API

All engine functions are exposed under the global `Engine` table:
```lua
Engine.function_name(params...)
```

Available modules and functions:
- **Core / Entities:** `window_init`, `create_entity`, `destroy_entity`
- **Input:** `IsActionPressed`
- **Transform & Physics:** `get_position`, `set_position`, `get_velocity`, `set_velocity`, `is_collide`
- **Rendering & Animation:** `set_flip`, `play_animation`
- **Tile Map (`Engine.tile_map`):** `load`
- **Camera (`Engine.camera`):** `set_target`, `get_target`, `set_offset`, `get_offset`, `set_zoom`, `get_zoom`, `set_rotation`

See [docs](docs/API.md) for detailed definitions and usage.

---

## VS Code Autocomplete

1. Install the [Lua Language Server (`sumneko.lua`)](https://marketplace.visualstudio.com/items?itemName=sumneko.lua) extension in VS Code.
2. Copy `engine_api.lua` from this repository into your game's working directory to enable autocomplete and type hints.

---

## Roadmap / TODO

- [ ] Optimize the collision system (currently $O(N^2)$)
- [ ] Upgrade the editor using Clay and improve usability
- [ ] Add more Lua bindings to cover raylib features (mouse clicks, mouse movement, etc.)
- [ ] Optimize tile map collision detection
- [ ] Support multiple layers in the tile map system
- [ ] Build a better error handling system
- [ ] Add optional bindings for other languages (e.g., Odin or Python 3) — contributions welcome!
- [ ] Add the rotation to the collision
## Experimental

I am considering an experimental branch switching from raylib to **SDL3**. If you are interested, feel free to fork the repo and contribute!

## License

See [LICENSE](LICENSE) for details.