#pragma once
#include "mylua.h"
#include <stdbool.h>
#include "input.h"
#include "TileMap/TileMap.h"

bool IsWindowInitialized(void);
void RegisterEngineFunctions(lua_State *L);
int C_CreateEntity(lua_State *L);
int C_Window_Initialize(lua_State * L);
void RegisterMapAction(Map map);
void UnloadTextureCache(void);
Texture2D GetOrLoadTexture(const char* path);
TileMap * GetActiveTileMap(void);
Camera2D GetActiveCamera(void);