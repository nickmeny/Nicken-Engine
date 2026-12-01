#include "mylua.h"

void cooking(char tmj_file[])
{
    lua_State *L = luaL_newstate();
    luaL_openlibs(L);
    if (luaL_dostring(L, "package.path = package.path .. ';scripts/?.lua'") != LUA_OK) {
            printf("Warning: Failed to update package.path: %s\n", lua_tostring(L, -1));
            lua_pop(L, 1); //clean the stack for errors
    }
    
    lua_pushstring(L, tmj_file);
    lua_setglobal(L, "INPUT_TMJ_PATH");

    if (luaL_dofile(L, "./scripts/assets_cooker.lua") != LUA_OK) {
        printf("Error: %s\n", lua_tostring(L, -1));
        lua_close(L);
        return;
    }
    lua_close(L);
}