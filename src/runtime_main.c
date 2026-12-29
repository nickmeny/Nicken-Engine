#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "raylib.h"
#include "mylua.h"
#include "lua_bindings.h"
#include "ECS.h"
#include "engine_conf.h"
#include "error_handle.h"
#include "TileMap/TileMap.h"
#include "TileMap/TileMapCollision.h"

static int comparer(Pointer a, Pointer b) {
    return strcmp((const char *)a, (const char *)b);
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    SetTraceLogLevel(LOG_WARNING);
    ChangeDirectory(GetApplicationDirectory());

    Map map_keybinds = map_create(comparer, free, free);
    map_set_hash_function(map_keybinds, hash_string);

    EngineConfig config = GetDefaultConfig();
    LoadEngineConfigs(NULL, &config);
    LoadKeyBindings(config.KeyBindingsNameFile, map_keybinds);
    error_string(error_get());
    RegisterMapAction(map_keybinds);

    SetConfigFlags(FLAG_VSYNC_HINT);
    InitWindow(config.windowWidth, config.windowHeight, "My Nicken Game");
    SetTargetFPS(config.targetFPS);

    InitECS(MAX_ENTITIES);

    lua_State *L = luaL_newstate();
    luaL_openlibs(L);
    RegisterEngineFunctions(L);

    if (luaL_dofile(L, "main.lua") != LUA_OK) {
        TraceLog(LOG_ERROR, "Lua Error: %s", lua_tostring(L, -1));
        FreeECS();
        UnloadTextureCache();
        CloseWindow();
        lua_close(L);
        map_destroy(map_keybinds);
        return 1;
    }

    lua_getglobal(L, "Init");
    if (lua_isfunction(L, -1)) {
        if (lua_pcall(L, 0, 0, 0) != LUA_OK) {
            TraceLog(LOG_ERROR, "ERROR in Lua Init: %s", lua_tostring(L, -1));
            lua_pop(L, 1);
        }
    } else {
        lua_pop(L, 1);
    }

    TileMap *tileMap = GetActiveTileMap();

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        lua_getglobal(L, "Update");
        if (lua_isfunction(L, -1)) {
            lua_pushnumber(L, dt);
            if (lua_pcall(L, 1, 0, 0) != LUA_OK) {
                TraceLog(LOG_ERROR, "ERROR in Lua Update: %s", lua_tostring(L, -1));
                lua_pop(L, 1);
            }
        } else {
            lua_pop(L, 1);
        }

        ECS_MovementSystem(dt);
        UpdateTileMapCollisions(tileMap);
        ECS_CollisionSystem(dt);
        ECS_UpdateAnimationSystem(dt);

        Camera2D camera = GetActiveCamera();
        BeginDrawing();
        ClearBackground(DARKGRAY);
        if (tileMap && tileMap->tile_set) {
            Texture2D tileMap_tex = GetOrLoadTexture(tileMap->tile_set->image_path);
            TileMapRenderSystem(tileMap, tileMap_tex, camera);
        }
        ECS_RenderSystem(camera);
        EndDrawing();
    }

    UnloadTextureCache();
    FreeECS();
    CloseWindow();
    lua_close(L);
    map_destroy(map_keybinds);
    return 0;
}