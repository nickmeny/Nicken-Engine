# API Reference

## Table of Contents
- [`Engine`](#engine)
- [`Engine.camera`](#enginecamera)
- [`Engine.tile_map`](#enginetile_map)
- [Types & Aliases](#types--aliases)
- [Classes & Components](#classes--components)

---

## `Engine`

### `Engine.IsActionPressed(action_name)`

Returns true while the key bound to `action_name` is held down (`IsKeyDown`).

| Parameter | Type | Description |
|---|---|---|
| `action_name` | `string` | Registered action name |

**Returns:** `boolean` (`is_pressed`) — False if unmapped or not currently held down

### `Engine.create_entity(config?, override_config?)`

Creates a new entity in the ECS. Returns an empty entity ID if `config` is omitted.
Raises an error if MAX_ENTITIES is reached.

| Parameter | Type | Description |
|---|---|---|
| `config?` | `Engine.EntityConfig` | Component definitions table (mutated in place if `override_config` is passed) |
| `override_config?` | `Engine.EntityConfig` | Shallow key overrides applied into `config` |

**Returns:** `integer` (`entity_id`) — The created entity ID

### `Engine.destroy_entity(id)`

Destroys an entity and frees its ID.

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |

### `Engine.get_position(id)`

Gets an entity's position component. Returns `0, 0` if missing.

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |

**Returns:** `number` (`x`) — X position, `number` (`y`) — Y position

### `Engine.get_rotation(id)`

Gets the rotation of a sprite component of a entity

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |

**Returns:** `number` (`rx`) — the rotation in X axis, `number` (`ry`) — the rotation in Y axis

### `Engine.get_velocity(id)`

Gets an entity's velocity component. Returns `0, 0` if missing.

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |

**Returns:** `number` (`vx`) — X velocity, `number` (`vy`) — Y velocity

### `Engine.is_collide(id1, id2)`

Checks whether two entities collided in the current frame's collision events.

| Parameter | Type | Description |
|---|---|---|
| `id1` | `integer` | First entity ID |
| `id2` | `integer` | Second entity ID |

**Returns:** `boolean` (`is_colliding`)

### `Engine.play_animation(id, anim_name)`

Plays an animation clip by name on an entity (no-op if it has no animation component).

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |
| `anim_name` | `string` | Clip name defined in `animation.animations` |

### `Engine.set_flip(id, flip_x?, flip_y?)`

Sets the sprite flip flags for an entity (no-op if it has no sprite component).

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |
| `flip_x?` | `boolean` | Flip horizontally (default: false) |
| `flip_y?` | `boolean` | Flip vertically (default: false) |

### `Engine.set_position(id, x, y)`

Updates an entity's position component, or adds one if missing.

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |
| `x` | `number` | New X position |
| `y` | `number` | New Y position |

### `Engine.set_velocity(id, vx, vy)`

Updates an entity's velocity component, or adds one if missing.

| Parameter | Type | Description |
|---|---|---|
| `id` | `integer` | Entity ID |
| `vx` | `number` | New X velocity |
| `vy` | `number` | New Y velocity |

### `Engine.window_init(width, height, title)`

Initializes the application window and sets target FPS to 60.

| Parameter | Type | Description |
|---|---|---|
| `width` | `integer` | Window width in pixels |
| `height` | `integer` | Window height in pixels |
| `title` | `string` | Window title |

---

## `Engine.camera`

### `Engine.camera.get_offset()`

Gets the active 2D camera screen offset.

**Returns:** `number` (`x`) — Offset X coordinate, `number` (`y`) — Offset Y coordinate

### `Engine.camera.get_target()`

Gets the active 2D camera target position.

**Returns:** `number` (`x`) — Target X coordinate, `number` (`y`) — Target Y coordinate

### `Engine.camera.get_zoom()`

Gets the active 2D camera zoom factor.

**Returns:** `number` (`zoom`) — Current zoom level

### `Engine.camera.set_offset(x, y)`

Sets the active 2D camera screen offset.

| Parameter | Type | Description |
|---|---|---|
| `x` | `number` | Offset X coordinate |
| `y` | `number` | Offset Y coordinate |

### `Engine.camera.set_rotation(rotation)`

Sets the active 2D camera rotation angle.

| Parameter | Type | Description |
|---|---|---|
| `rotation` | `number` | Rotation angle in degrees (default engine value: 0.0) |

### `Engine.camera.set_target(x, y)`

Sets the active 2D camera target position in world space.

| Parameter | Type | Description |
|---|---|---|
| `x` | `number` | Target X coordinate |
| `y` | `number` | Target Y coordinate |

### `Engine.camera.set_zoom(zoom)`

Sets the active 2D camera zoom factor.

| Parameter | Type | Description |
|---|---|---|
| `zoom` | `number` | Zoom level (default engine value: 2.0) |

---

## `Engine.tile_map`

### `Engine.tile_map.load(file_name)`

Loads and parses a `.bin` tile map file as the active map.
Returns nothing on success and `nil` on failure.

| Parameter | Type | Description |
|---|---|---|
| `file_name` | `string` | Path to the `.bin` file |

---

## Types & Aliases

- **`Engine.CollisionType`**: `Engine.CollisionType`
- **`Engine.ColorName`**: `Engine.ColorName`
- **`Engine.MeshType`**: `Engine.MeshType`

---

## Classes & Components

### `Engine.AnimationClipComponent`

| Field | Type | Description |
|---|---|---|
| `frames?` | `integer` | Number of frames in clip (default: 1) |
| `loop?` | `boolean` | Loop animation (default: true) |
| `row?` | `integer` | Sprite sheet row index (default: 0) |
| `speed?` | `number` | Playback speed (default: 10.0) |

### `Engine.AnimationComponent`

| Field | Type | Description |
|---|---|---|
| `animations?` | `table<string, Engine.AnimationClipComponent>` | Map of clip name to clip definition |
| `default_animation?` | `string` | Name of the initial animation (falls back to first clip if omitted) |
| `frame_height?` | `integer` | Height of a single frame (default: 32) |
| `frame_width?` | `integer` | Width of a single frame (default: 32) |

### `Engine.CollisionComponent`

| Field | Type | Description |
|---|---|---|
| `is_static?` | `boolean` | Whether the collider is static (default: false) |
| `layer?` | `integer` | Collision layer bitmask (default: 1) |
| `mask?` | `integer` | Collision mask bitmask (default: 1) |
| `offset?` | `Engine.Vec2` | Collider offset (default: { x = 0.0, y = 0.0 }) |
| `size?` | `Engine.Vec2` | Collider size (default: { x = 10.0, y = 10.0 }) |
| `type?` | `"circle"\|"rec"` | Collider shape (default: "rec") |

### `Engine.ColorRGBA`

| Field | Type | Description |
|---|---|---|
| `a?` | `integer` | Alpha channel 0-255 (default: 255) |
| `b?` | `integer` | Blue channel 0-255 (default: 255) |
| `g?` | `integer` | Green channel 0-255 (default: 255) |
| `r?` | `integer` | Red channel 0-255 (default: 255) |

### `Engine.EntityConfig`

| Field | Type | Description |
|---|---|---|
| `animation?` | `Engine.AnimationComponent` | — |
| `collision?` | `Engine.CollisionComponent` | — |
| `mesh?` | `Engine.MeshComponent` | — |
| `position?` | `Engine.PositionComponent` | — |
| `texture?` | `Engine.TextureComponent` | — |
| `velocity?` | `Engine.VelocityComponent` | — |

### `Engine.IntVec2`

| Field | Type | Description |
|---|---|---|
| `x?` | `integer` | — |
| `y?` | `integer` | — |

### `Engine.MeshComponent`

| Field | Type | Description |
|---|---|---|
| `color?` | `"black"\|"blue"\|"gray"\|"green"\|"red"...(+3)` | Color name or RGBA table (default: "white") |
| `layer?` | `integer` | Render layer (default: 0) |
| `size?` | `Engine.IntVec2` | Size table (default: { x = 10, y = 10 }; omitted fields inside table default to 1) |
| `type?` | `"circle"\|"rec"` | Shape type; other values result in MESH_NONE (default: "rec") |

### `Engine.PositionComponent`

| Field | Type | Description |
|---|---|---|
| `x?` | `number` | X position (default: 0.0) |
| `y?` | `number` | Y position (default: 0.0) |

### `Engine.TextureComponent`

| Field | Type | Description |
|---|---|---|
| `flip_x?` | `boolean` | Flip horizontally (default: false) |
| `flip_y?` | `boolean` | Flip vertically (default: false) |
| `frame?` | `Engine.Vec2` | Source frame offset (default: { x = 0.0, y = 0.0 }) |
| `layer?` | `integer` | Render layer (default: 0) |
| `origin?` | `Engine.Vec2` | Source pivot origin in values 0 to 1 (default: {x=0.5, y=0.5}) |
| `path` | `string` | Path to the texture asset (required; cached by path) |
| `size?` | `Engine.TextureSize` | Draw size; falls back to frame size or full texture dimensions |
| `src_x?` | `number` | Source X offset (only used when `frame` is omitted) (default: 0.0) |
| `src_y?` | `number` | Source Y offset (only used when `frame` is omitted) (default: 0.0) |

### `Engine.TextureSize`

| Field | Type | Description |
|---|---|---|
| `h?` | `number` | Height alias (used if `y` is omitted or < 0) |
| `w?` | `number` | Width alias (used if `x` is omitted or < 0) |
| `x?` | `number` | Width (takes priority over `w` if >= 0) |
| `y?` | `number` | Height (takes priority over `h` if >= 0) |

### `Engine.Vec2`

| Field | Type | Description |
|---|---|---|
| `x?` | `number` | — |
| `y?` | `number` | — |

### `Engine.VelocityComponent`

| Field | Type | Description |
|---|---|---|
| `vx?` | `number` | X velocity (default: 0.0) |
| `vy?` | `number` | Y velocity (default: 0.0) |
