local json = require("json")
local ffi = require("ffi")
local input_path = INPUT_TMJ_PATH or "testtilemap.tmj"


local function get_absolute_path(relative_path)
    local handle = io.popen("pwd")
    local current_dir = handle:read("*a"):gsub("%s+", "") -- clean from the new
    handle:close()

    
    local cmd = "realpath -m " .. current_dir .. "/" .. relative_path
    local f_handle = io.popen(cmd)
    local abs_path = f_handle:read("*a"):gsub("%s+", "")
    f_handle:close()

    return abs_path
end


local function pack_i4(val)
    val = tonumber(val) or 0
    local buf = ffi.new("int[1]", val)
    return ffi.string(buf, 4) -- return  4 raw bytes of int
end

print(input_path)
local file = io.open(input_path,"r")
if not file then
    error("File not find")
end
local content = file:read("*a")
file:close()
local map_data = json.decode(content)
local width = map_data.width
local height = map_data.height
-- local tile_height = map_data.tile_height
-- local tile_width = map_data.width
local tile_sets = map_data.tilesets
local layers = map_data.layers
assert(width and height,"Not dimensions of the map")
assert(layers and #layers>0,"No layers in the map")
local bin_file = io.open("map.bin","wb")
bin_file:write(pack_i4(width))
bin_file:write(pack_i4(height))
bin_file:write(pack_i4(#layers))
bin_file:write(pack_i4(#tile_sets))
for _,layer in ipairs(layers) do
    if layer.type == "tilelayer" then
        local layer_width = layer.width
        local layer_height = layer.height
        local layer_id = layer.id
        local layer_x = layer.x
        local layer_y = layer.y
        bin_file:write(pack_i4(layer_width))
        bin_file:write(pack_i4(layer_height))
        bin_file:write(pack_i4(layer_id))
        bin_file:write(pack_i4(layer_x))
        bin_file:write(pack_i4(layer_y))

        for _, tile_id in ipairs(layer.data) do
            bin_file:write(pack_i4(tile_id))
        end
    end
end
for _,tile_set in ipairs(tile_sets) do
    local tile_height = tile_set.tileheight
    local tile_width = tile_set.tilewidth
    local image_path = tile_set.image
    local tmj_dir = input_path:match("^(.-)[^/]+$") or ""
    image_path = image_path:gsub("^%./", "")
    local full_relative_path = tmj_dir .. image_path
    local abs_path = get_absolute_path(full_relative_path)
    local path_len = #abs_path
    local columns = tile_set.columns
    local tile_count = tile_set.tilecount
    bin_file:write(pack_i4(columns))
    bin_file:write(pack_i4(tile_count))
    bin_file:write(pack_i4(tile_width))
    bin_file:write(pack_i4(tile_height))
    bin_file:write(pack_i4(path_len))
    local solid_flags = {}

    for i=1,tile_count do
        solid_flags[i] = 0
    end
    local tiles = tile_set.tiles
    if tiles then
        for _,tile_entry in ipairs(tiles) do
            if tile_entry.id ~=nil and tile_entry.properties then
                for _, prop in ipairs(tile_entry.properties) do
                    if prop.name == "solid" and prop.value == true then
                        solid_flags[tile_entry.id+1] = 1
                    end
                end
            end
        end
    end
    for i=1,tile_count do
        bin_file:write(pack_i4(solid_flags[i]))
    end
    bin_file:write(abs_path)

end
bin_file:close()

