# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [0.4.8] - 2026-12-29
### Added
    1. Add the camera entity in the lua api, so the user can make camera movment.
    2. Add the ability to export a game.
### Changed
    The fowllings files were edited:
        - `engine_conf.c`
        - `engine_api.lua`
        - `README.md`
### Deprecated
### Removed
    1. Removed the old build system with MakeFile. Now the project is only build with CMake. 
    2. Removed from examples the `player.lua` ( it was from GUI tests).
### Fixed 
    1. Fix compability issues with build system, on windows.
    2. Fix small memory leaks and issues with unclosed files.
    3. Update the engine autocomplete file for the VS code. 
    4. Udate the Docs.

## [0.4.7] - 2026-12-01
### Added
    1. Add TileMap to the engine 
    2. Add collision to the tile map
    3. Add the example folder, with a top down movmnet and a tile map example inside
    4. Add the utils file that has functions tha help with the file system in engine
    5. Add the assets cooker CLI command.
    In this version I have done a first step to the the error handle in the engine.
### Changed
    The fowllings files were edited:
        - `CLI.c`
        - `engine_config.h`
        - `main.c`
### Deprecated
    The lua bindings for auto complete in VS CODE is Deprecated and it needs a update
### Removed
### Fixed 
    I fix the project initilization to be more responsive. With the `util.c` the engine can run more independable with out the need to be in the project root

## [0.4.6] - 2026-10-02

### Added

- Animation state machine: animations are registered under a name, so one entity can hold several animations and switch between them at runtime.
- `Engine.play_animation` Lua binding.
- `Engine.delete_entity` Lua binding.
- Support for multi-row spritesheets, for both textures and animations.

### Changed

- Reworked animation handling across `ECS.c`, `ECS.h`, `ECS_Types.h` and `lua_bindings.c`. Multi-row spritesheets could not be animated before, because only a single row of frames was understood; now each row is a frame.

## [0.4.5] - 2026-09-17

### Added

- Sprite rendering: the sprite component existed since the first version but nothing drew it, now textures are loaded and blitted, with the option to flip on the `x` or `y` axis.
- Animation system and the animation component.
- Debug drawing for collisions.

### Changed

- Small rendering fixes. The animation system was still rough at this point: it had bugs and its Lua interface was awkward to use.

### Fixed

- Lua binding stack pop/push bugs.

## [0.4.4] - 2026-09-16

### Changed

- Rewrote the ECS to use component pools (sparse and dense tables) instead of a bitmask per entity. Systems used to filter entities like this:

  ```c
  uint32_t mask = COMPOMENT_X | COMPOMENT_Y;
  if ((ecs.entity_bitmask[i] & mask) != mask) continue;
  ```

  That worked, but as rendering grew more complex and the entity count grew with it, the global entity table thrashed the cache. The pool layout keeps the data the systems touch close together.
- Dropped `vector` and `map` from the batch renderer, removing the malloc/realloc work that happened on every frame.

### Fixed

- Sprite and mesh rendering now share a single render loop.

## [0.4.3] - 2026-09-13

### Changed

- Reworked batch rendering around one `shapes.fs` shader that draws rectangles and circles in the same pass. Previously the GPU had to flush the shader for every mesh, and circles lived in their own `circle.fs` shader, which is now gone.
- Raised `MAX_ENTITIES` from 10,000 to 100,000.

### Deprecated

- The VS Code auto-complete definitions in `engine_api.lua` are out of date and need to be regenerated against the current bindings.

## [0.4.2] - 2026-09-13

### Added

- Editor: export the scene tree (`scene_export.c`), which writes the current editor scene out as a Lua script.
- `Engine.get_position` and `Engine.get_velocity` Lua bindings.

### Changed

- Collision handling moved out of `collision_system.c` and into the ECS, on top of the vendored `cute_c2` library, so collisions are resolved as part of the entity systems.

## [0.4.1] - 2026-09-10

### Added

- Grid-based collision detection, replacing the previous per-entity checks.
- `Engine.is_collide` Lua binding, with the collision type (`"rec"`, `"circle"`) resolved from Lua.

## [0.4.0] - 2026-09-08

### Changed

- Dropped the vendored theme dump that came in with the editor; a single style is kept instead of ~190 generated theme files.

### Added

- Documented the editor in the README, along with the collision system being marked as under development.

## [0.3.0] - 2026-09-08

### Added

- GUI node system (`node.h`, `node_types.h`): the editor draws its widgets as nodes with their own types and handlers.
- Per-entity collision editing in the editor, so each node exposes its collision type, box bounds, circle center and circle radius.
- Editor collision tools for editing the collision shapes directly.

## [0.2.0] - 2026-09-08

### Added

- Editor window, launched with `./engine editor`: an entity/component list, a toolbar and the GUI handlers behind them.
- Vendored themes for the editor GUI.

## [0.1.0] - 2026-09-05

### Added

- First working engine: CLI (`init`, `run`), a raylib window, and a bitmask ECS with a free list and position, velocity and mesh components (`rec` and `circle`).
- `.nik` engine configuration file, parsed with custom parser , generated by `./engine init`.
- Keybindings loaded from `keys.json` and queried from Lua by action name.
- LuaJIT bindings, plus `engine_api.lua` for VS Code auto-complete.
- Custom `Map` and `Vector` containers.
