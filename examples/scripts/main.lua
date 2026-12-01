local player = Engine.create_entity({
    position = { x = 100, y = 100 },
    texture = { path = "./examples/assets/Sprite-0001-Sheet.png" },
    animation = {
        frame_width = 16,
        frame_height = 16,
        animations = {
            idle   = { row = 0, frames = 3, speed = 6, loop = true },
            run    = { row = 1, frames = 3, speed = 6, loop = true },
            attack = { row = 2, frames = 2, speed = 6, loop = false }
        },
        default_animation = "idle"
    },
    collision = {
        type = "rec",
        size = { x = 16, y = 16 },
        layer = 1,
        mask = 1,
        is_static = false
    }
})

function Init()
    Engine.tile_map.load("./examples/assets/map.bin")
end

function Update(dt)
        Engine.set_velocity(player,0,0)
    if Engine.IsActionPressed("Left") then
        Engine.set_velocity(player,-30,0)
        Engine.play_animation(player, "run")
        Engine.set_flip(player, true, false)
    elseif Engine.IsActionPressed("Right") then
        Engine.set_velocity(player,30,0)
        Engine.play_animation(player, "run")
        Engine.set_flip(player, false, false)
    elseif Engine.IsActionPressed("Down") then
        Engine.set_velocity(player,0,30)
        Engine.play_animation(player, "run")
        Engine.set_flip(player, false, false)
    elseif Engine.IsActionPressed("Up") then
        Engine.set_velocity(player,0,-30)
        Engine.play_animation(player, "run")
        Engine.set_flip(player, false, false)
    else
        Engine.play_animation(player, "idle")
    end
end