---@meta Engine

---@alias Engine.ColorName
---| "red"
---| "green"
---| "blue"
---| "black"
---| "gray"
---| "yellow"
---| "white"

---@alias Engine.MeshType "rec" | "circle"
---@alias Engine.CollisionType "rec" | "circle"

---@class Engine.ColorRGBA
---@field r? integer Red channel 0-255 (default: 255)
---@field g? integer Green channel 0-255 (default: 255)
---@field b? integer Blue channel 0-255 (default: 255)
---@field a? integer Alpha channel 0-255 (default: 255)

---@class Engine.Vec2
---@field x? number
---@field y? number

---@class Engine.IntVec2
---@field x? integer
---@field y? integer

---@class Engine.TextureSize
---@field x? number Width (takes priority over `w` if >= 0)
---@field w? number Width alias (used if `x` is omitted or < 0)
---@field y? number Height (takes priority over `h` if >= 0)
---@field h? number Height alias (used if `y` is omitted or < 0)

---@class Engine.PositionComponent
---@field x? number X position (default: 0.0)
---@field y? number Y position (default: 0.0)

---@class Engine.VelocityComponent
---@field vx? number X velocity (default: 0.0)
---@field vy? number Y velocity (default: 0.0)

---@class Engine.MeshComponent
---@field type? Engine.MeshType Shape type; other values result in MESH_NONE (default: "rec")
---@field size? Engine.IntVec2 Size table (default: { x = 10, y = 10 }; omitted fields inside table default to 1)
---@field color? Engine.ColorName | Engine.ColorRGBA Color name or RGBA table (default: "white")
---@field layer? integer Render layer (default: 0)

---@class Engine.CollisionComponent
---@field type? Engine.CollisionType Collider shape (default: "rec")
---@field size? Engine.Vec2 Collider size (default: { x = 10.0, y = 10.0 })
---@field offset? Engine.Vec2 Collider offset (default: { x = 0.0, y = 0.0 })
---@field layer? integer Collision layer bitmask (default: 1)
---@field is_static? boolean Whether the collider is static (default: false)
---@field mask? integer Collision mask bitmask (default: 1)

---@class Engine.TextureComponent
---@field path string Path to the texture asset (required; cached by path)
---@field layer? integer Render layer (default: 0)
---@field size? Engine.TextureSize Draw size; falls back to frame size or full texture dimensions
---@field frame? Engine.Vec2 Source frame offset (default: { x = 0.0, y = 0.0 })
---@field src_x? number Source X offset (only used when `frame` is omitted) (default: 0.0)
---@field src_y? number Source Y offset (only used when `frame` is omitted) (default: 0.0)
---@field origin? Engine.Vec2 Source pivot origin in values 0 to 1 (default: {x=0.5, y=0.5})
---@field flip_x? boolean Flip horizontally (default: false)
---@field flip_y? boolean Flip vertically (default: false)

---@class Engine.AnimationClipComponent
---@field row? integer Sprite sheet row index (default: 0)
---@field frames? integer Number of frames in clip (default: 1)
---@field speed? number Playback speed (default: 10.0)
---@field loop? boolean Loop animation (default: true)

---@class Engine.AnimationComponent
---@field frame_width? integer Width of a single frame (default: 32)
---@field frame_height? integer Height of a single frame (default: 32)
---@field animations? table<string, Engine.AnimationClipComponent> Map of clip name to clip definition
---@field default_animation? string Name of the initial animation (falls back to first clip if omitted)

---@class Engine.EntityConfig
---@field position? Engine.PositionComponent
---@field velocity? Engine.VelocityComponent
---@field mesh? Engine.MeshComponent
---@field collision? Engine.CollisionComponent
---@field texture? Engine.TextureComponent
---@field animation? Engine.AnimationComponent

---@class Engine
Engine = {}

---Initializes the application window and sets target FPS to 60.
---@param width integer Window width in pixels
---@param height integer Window height in pixels
---@param title string Window title
function Engine.window_init(width, height, title) end

---Creates a new entity in the ECS. Returns an empty entity ID if `config` is omitted.
---Raises an error if MAX_ENTITIES is reached.
---@param config? Engine.EntityConfig Component definitions table (mutated in place if `override_config` is passed)
---@param override_config? Engine.EntityConfig Shallow key overrides applied into `config`
---@return integer entity_id The created entity ID
function Engine.create_entity(config, override_config) end

---Returns true while the key bound to `action_name` is held down (`IsKeyDown`).
---@param action_name string Registered action name
---@return boolean is_pressed False if unmapped or not currently held down
function Engine.IsActionPressed(action_name) end

---Updates an entity's position component, or adds one if missing.
---@param id integer Entity ID
---@param x number New X position
---@param y number New Y position
function Engine.set_position(id, x, y) end

---Updates an entity's velocity component, or adds one if missing.
---@param id integer Entity ID
---@param vx number New X velocity
---@param vy number New Y velocity
function Engine.set_velocity(id, vx, vy) end

---Checks whether two entities collided in the current frame's collision events.
---@param id1 integer First entity ID
---@param id2 integer Second entity ID
---@return boolean is_colliding
function Engine.is_collide(id1, id2) end

---Gets an entity's velocity component. Returns `0, 0` if missing.
---@param id integer Entity ID
---@return number vx X velocity
---@return number vy Y velocity
function Engine.get_velocity(id) end

---Gets an entity's position component. Returns `0, 0` if missing.
---@param id integer Entity ID
---@return number x X position
---@return number y Y position
function Engine.get_position(id) end

---Sets the sprite flip flags for an entity (no-op if it has no sprite component).
---@param id integer Entity ID
---@param flip_x? boolean Flip horizontally (default: false)
---@param flip_y? boolean Flip vertically (default: false)
function Engine.set_flip(id, flip_x, flip_y) end

---Plays an animation clip by name on an entity (no-op if it has no animation component).
---@param id integer Entity ID
---@param anim_name string Clip name defined in `animation.animations`
function Engine.play_animation(id, anim_name) end

---Gets the rotation of a sprite component of a entity
---@param id integer Entity ID
---@return number rx the rotation in X axis
---@return number ry  the rotation in Y axis 
function Engine.get_rotation(id) end

---Rotate the sprite the deg amount
---@param id integer Entity ID
---@param deg integer the degrees of the rotation the sprite comp want to rotate
function set_rotation(id,deg)end

---Set the pivot point origin
---@param id integer Entity ID
---@param ox number the amount of x axis the pivoit point is, values between 0 and 1 ( 0.5 is the middle)
---@param oy number the amount of y axis the pivot point is, values between 0 and 1 (0.5 is the middle)
function set_origin(id,ox,oy)end

---The origin values
---@param id integer Entity ID
---@return number ox the value between (0,1) the pivot is in x axis
---@return number oy the value between (0,1) the pivot is in y axis
function get_origin(id)end

---Destroys an entity and frees its ID.
---@param id integer Entity ID
function Engine.destroy_entity(id) end

---@class Engine.TileMap
Engine.tile_map = {}

---Loads and parses a `.bin` tile map file as the active map.
---Returns nothing on success and `nil` on failure.
---@param file_name string Path to the `.bin` file
function Engine.tile_map.load(file_name) end

---@class Engine.Camera
Engine.camera = {}

---Sets the active 2D camera target position in world space.
---@param x number Target X coordinate
---@param y number Target Y coordinate
function Engine.camera.set_target(x, y) end

---Gets the active 2D camera target position.
---@return number x Target X coordinate
---@return number y Target Y coordinate
function Engine.camera.get_target() end

---Sets the active 2D camera screen offset.
---@param x number Offset X coordinate
---@param y number Offset Y coordinate
function Engine.camera.set_offset(x, y) end

---Gets the active 2D camera screen offset.
---@return number x Offset X coordinate
---@return number y Offset Y coordinate
function Engine.camera.get_offset() end

---Sets the active 2D camera zoom factor.
---@param zoom number Zoom level (default engine value: 2.0)
function Engine.camera.set_zoom(zoom) end

---Gets the active 2D camera zoom factor.
---@return number zoom Current zoom level
function Engine.camera.get_zoom() end

---Sets the active 2D camera rotation angle.
---@param rotation number Rotation angle in degrees (default engine value: 0.0)
function Engine.camera.set_rotation(rotation) end