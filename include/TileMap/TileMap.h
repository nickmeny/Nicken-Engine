#pragma once
#include <stdint.h>
#include "raylib.h"

typedef enum{
    ORTHOGONAL
}MapType;

#pragma pack(push,1)
typedef struct 
{
    uint32_t columns;
    uint32_t tilecount;
    uint32_t tilewidth;
    uint32_t tileheight;
    uint32_t path_len;
    uint32_t *solid;
    char image_path[];
}TileSet;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct 
{
    uint32_t width;
    uint32_t height;
    uint32_t layers_count;
    uint32_t tile_set_count;
}MapHeader;
#pragma pack(pop)

#pragma pack(push,1)
typedef struct{
    uint32_t width;   
    uint32_t height;  
    uint32_t id;      
    uint32_t x;       
    uint32_t y;       
    uint32_t data[];  
}TileMapLayer;
#pragma pack(pop)

typedef struct 
{
    MapHeader map_attr;
    MapType orientation;
    TileSet * tile_set;
    TileMapLayer * tile_map_layer;
    // uint32_t tile_height;
    // uint32_t tile_width;
}TileMap;





void DebugTileMap(TileMap* tile_map);
TileMap* ParseTMJ(const char * tmj_path);
void TileMapRenderSystem(TileMap* tileMap,Texture2D tex,Camera2D camera);
