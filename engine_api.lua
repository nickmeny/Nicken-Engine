---@meta This is a file only for autocomplete in VS Code. It has not any other use. IMPORTANT. IT IS DEPRECATED. TO GET THE FULL ENGINE API READ THE lua_binding.c 

---@class Engine
Engine = {}


---Creates a new entity in the ECS
---@param config table
---* `config` table declaration of components (position, mesh, velocity,collision,texture,animation)
---* `ovveride_config` overide a specific compoment from the config ( optional)
---@return integer entity_id The id of the entity
function Engine.create_entity(config,ovveride_config) end

---Updates the postion of a entity
---@param id integer
---@param x number
---@param y number
---* `id` integer Entity ID
---* `x `number the x position
---* `y `number the y postion
function Engine.set_position(id, x, y) end



---Updates the velocity of an Entity.
---@param id integer
---@param vx number
---@param vy number
---* `id` integer Entity ID
---* `vx` number The velocity in X axis
---* `vy` number The velocity in Y axis
function Engine.set_velocity(id, vx, vy) end


---Check if 2 entities are colliding
---@param id1 integer
---@param id2 integer
---* `id1` the id of the first entity.
---* `id2` the id of the second entity
---@return boolean is_collide true or false if the 2 entities are colliding
function Engine.is_collide(id1,id2) end

---It Checks if a a action has been pressed
---@param action_name string
---* `action_name` string name of Action (e.x. "MoveRight")
---@return boolean is_pressed
function Engine.IsActionPressed(action_name) end

---Get the velocity of a entity
---@param id integer
---@return table velocity_component -- the table of velocity with 2 numbers vx and vy
function Engine.get_velocity(id) end


--- A getter to get the postion component of a entity
---@param id integer -- The entity id
---@return table position_component -- ASDASD
function Engine.get_position(id) end

function set_flip()end


---comment
---* id integer
---* anim_name any
function play_animation(id,anim_name)end

function destroy_entity()end