#include "libs/cJSON.h"
#include <stdint.h>
#include <stdio.h>
#include "utils.h"
#include "error_handle.h"
#include "raylib.h"
#include "rlgl.h"
#include "TileMap/TileMap.h"
#define STB_DS_IMPLEMENTATION
#include "libs/stb_ds.h"




static TileMapLayer* InitMapLayers(MapHeader * header,FILE * f)
{
    int tile_count = header->height * header->width; //The number of tiles the tile map has
    TileMapLayer * map_layers = malloc(sizeof(TileMapLayer)+sizeof(uint32_t)*tile_count);
    if(!map_layers)
    {
        error_set(ERR_OUT_OF_MEM);
        return NULL;
    }
    fread(map_layers,sizeof(*map_layers)+sizeof(uint32_t)*tile_count,1,f);
    return map_layers;
}

static TileSet* InitTileSet(MapHeader * header,FILE * f)
{
    uint32_t cols, t_count, t_w, t_h, p_len;
    fread(&cols, sizeof(uint32_t), 1, f);
    fread(&t_count, sizeof(uint32_t), 1, f);
    fread(&t_w, sizeof(uint32_t), 1, f);
    fread(&t_h, sizeof(uint32_t), 1, f);
    fread(&p_len, sizeof(uint32_t), 1, f);
    
    TileSet * tile_set = malloc(sizeof(*tile_set) + p_len+1);
    tile_set->columns = cols;
    tile_set->tilecount = t_count;
    tile_set->tilewidth = t_w;
    tile_set->tileheight = t_h;
    tile_set->path_len = p_len;
    tile_set->solid = malloc(t_count*sizeof(uint32_t));
    if(tile_set->solid)
    {
        fread(tile_set->solid,sizeof(uint32_t),t_count,f);
    }
    fread(tile_set->image_path, sizeof(char), p_len, f);
    tile_set->image_path[p_len] = '\0';
    return tile_set;
}

TileMap* ParseTMJ(const char * tmj_path)
{
    if(!tmj_path) return NULL; 
    printf("[DEBUG] TMJ PATH VALUE %s\n",tmj_path);
    FILE * f = fopen(tmj_path,"rb");
    if(!f) return NULL;
    MapHeader header;
    fread(&header,sizeof(MapHeader),1,f);
    TileMapLayer* layer = InitMapLayers(&header,f);
    TileSet * tile_set = InitTileSet(&header,f);
    TileMap* map = malloc(sizeof(*map));
    map->map_attr = header;
    map->orientation = ORTHOGONAL;
    map->tile_map_layer = layer;
    map->tile_set = tile_set;
    // DebugTileMap(map);
    return map;
}

void DebugTileMap(TileMap* tile_map)
{
    if (tile_map==NULL)
    {
        printf("[ERROR] Tile Map not Loaded\n");
        return;
    }
    // TileMap * tile_map = ParseTMJ(GetFileFromExtesion(GetApplicationDirectory(),".bin"));
    printf("------------------------TileMap Debug Screen------------------------\n");
    printf("\t*Tile Map Layers:\n");

    // uint32_t layers_count = tile_map->map_attr.layers_count;
    TileMapLayer* layer = tile_map->tile_map_layer;
    printf("-------------------Layer id %u-------------------\n",layer->id);
    printf("Height: %u\n",layer->height);
    printf("Width: %u\n",layer->width);
    printf("X: %u,Y: %u\n",layer->x,layer->y);
    uint32_t tile_count = layer->height * layer->width;
    printf("Layer tile Values:\n");
    for (uint32_t tile = 0; tile < tile_count; tile++)
    {
        printf("%2u ", layer->data[tile]);
        if ((tile + 1) % layer->width == 0)
        {
            printf("\n");
        }
    }
    if (tile_map->tile_set) {
        TileSet *ts = tile_map->tile_set;
        printf("-------------------TileSet Info-------------------\n");
        printf("Image Path: %s\n", ts->image_path);
        printf("Tile Size: %ux%u\n", ts->tilewidth, ts->tileheight);
        if (ts->solid != NULL && ts->tilecount > 0)
        {
            printf("Solid Flags (per tile local_id):\n");
            uint32_t cols = (ts->columns > 0) ? ts->columns : 1;
            for (uint32_t i = 0; i < ts->tilecount; i++)
            {
                printf("%2u ", ts->solid[i]);
                if ((i + 1) % cols == 0)
                {
                    printf("\n");
                }
            }
            if (ts->tilecount % cols != 0)
            {
                printf("\n");
            }
        }
    }
}


void TileMapRenderSystem(TileMap* tileMap,Texture2D tex,Camera2D camera)
{
    if(!tileMap || !tileMap->tile_set) return;
    TileSet* tileSet = tileMap->tile_set;
    float tex_w = (float)(tileSet->columns * tileSet->tilewidth);
    float tex_h = (float)((tileSet->tilecount / tileSet->columns) * tileSet->tileheight);
    uint32_t current_tex = (uint32_t)-1;
    bool in_batch = false;
    // for (uint32_t l = 0; l < tileMap->map_attr.layers_count; l++) { this line will be uncomment when the tile map can supprot multiple layers
        TileMapLayer *layer = tileMap->tile_map_layer;
        if (!layer) return;
        BeginMode2D(camera);
        for (uint32_t y = 0; y < layer->height; y++) { 
            for (uint32_t x = 0; x < layer->width; x++) {
                uint32_t raw_gid = layer->data[y * layer->width + x]; //get the tile id
                if (raw_gid == 0) continue; //if the tile is empty ( 0 ) skip

                //The tiled application use the 3 hight bits of a 32 bit number to keep if a tile is fliped or not. The other 29 bits keep the actual id. So i use a bitmask to 
                //check if the tile has to be flipped or not
                bool flip_x = (raw_gid & 0x80000000) != 0;
                bool flip_y = (raw_gid & 0x40000000) != 0;
                uint32_t gid = raw_gid & 0x1FFFFFFF;  //get the actuall id 

                uint32_t local_id = gid - 1; //make the id index 0 not in index 1
                //calculate the uv coord of the each tile to croop the tileset image 
                float u0 = (float)((local_id % tileSet->columns) * tileSet->tilewidth) / tex_w; 
                float v0 = (float)((local_id / tileSet->columns) * tileSet->tileheight) / tex_h;
                float u1 = u0 + ((float)tileSet->tilewidth / tex_w);
                float v1 = v0 + ((float)tileSet->tileheight / tex_h);

                if (flip_x) { float t = u0; u0 = u1; u1 = t; }
                if (flip_y) { float t = v0; v0 = v1; v1 = t; }

                float wx = (float)(x * tileSet->tilewidth);
                float wy = (float)(y * tileSet->tileheight);
                //a if statement to batch rendering
                if (tex.id != current_tex || !in_batch) {
                    if (in_batch) rlEnd(); 
                    current_tex = tex.id;
                    rlSetTexture(current_tex);
                    rlBegin(RL_QUADS);
                    in_batch = true;
                }
                //render the texture
                rlColor4ub(255, 255, 255, 255);
                rlTexCoord2f(u0, v0); rlVertex2f(wx, wy);
                rlTexCoord2f(u0, v1); rlVertex2f(wx, wy + tileSet->tileheight);
                rlTexCoord2f(u1, v1); rlVertex2f(wx + tileSet->tilewidth, wy + tileSet->tileheight);
                rlTexCoord2f(u1, v0); rlVertex2f(wx + tileSet->tilewidth, wy);
            }
        }
    // }

    if (in_batch) {
        rlEnd();
    }
    rlSetTexture(0);
    EndMode2D();
}