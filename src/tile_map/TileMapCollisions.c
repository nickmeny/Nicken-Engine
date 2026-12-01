#include "TileMap/TileMapCollision.h"
#include "ECS.h"
#include "libs/cute_c2.h"
#include <math.h>

static int ClampInt(int v, int lo, int hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void UpdateTileMapCollisions(TileMap *map)
{
    if (!map || !map->tile_set || !map->tile_set->solid) return;
    //get the tile set and the width and height
    TileSet *ts = map->tile_set;
    float tw = (float)ts->tilewidth;
    float th = (float)ts->tileheight;

    if (tw <= 0.0f || th <= 0.0f) return;
    //Get the layer
    TileMapLayer *layer = map->tile_map_layer;
    if (!layer || !layer->data || layer->width == 0 || layer->height == 0) return;

    int max_tx = (int)layer->width - 1;
    int max_ty = (int)layer->height - 1;

    for (uint32_t i = 0; i < ecs.collision.count; i++)
    {
        CollisionComponent *col = &ecs.collision.data[i];
        if (col->is_static) continue;

        uint32_t entity_id = ecs.collision.packed_to_entity[i];
        PositionComponent *pos = GetPosition(&ecs.position, entity_id);
        if (!pos) continue;

        VelocityComponent *vel = GetVelocity(&ecs.velocity, entity_id);

        float min_x = 0.0f, min_y = 0.0f, max_x = 0.0f, max_y = 0.0f;
        if (col->type == COLLISION_REC)
        {
            min_x = pos->x + col->offsets.x;
            min_y = pos->y + col->offsets.y;
            max_x = min_x + col->size.x;
            max_y = min_y + col->size.y;
        }
        else if (col->type == COLLISION_CIRCLE)
        {
            float r = col->size.x * 0.5f;
            float cx = pos->x + col->offsets.x + r;
            float cy = pos->y + col->offsets.y + r;
            min_x = cx - r;
            min_y = cy - r;
            max_x = cx + r;
            max_y = cy + r;
        }
        else continue;

        int tx0 = ClampInt((int)floorf(min_x / tw), 0, max_tx);
        int tx1 = ClampInt((int)floorf(max_x / tw), 0, max_tx);
        int ty0 = ClampInt((int)floorf(min_y / th), 0, max_ty);
        int ty1 = ClampInt((int)floorf(max_y / th), 0, max_ty);

        for (int ty = ty0; ty <= ty1; ty++)
        {
            for (int tx = tx0; tx <= tx1; tx++)
            {
                uint32_t raw_gid = layer->data[(uint32_t)ty * layer->width + (uint32_t)tx];
                uint32_t gid = raw_gid & 0x1FFFFFFF;
                if (gid == 0) continue;

                uint32_t local_id = gid - 1;
                if (local_id >= ts->tilecount || ts->solid[local_id] == 0) continue;

                c2AABB tile_box = {
                    .min = { (float)tx * tw, (float)ty * th },
                    .max = { (float)(tx + 1) * tw, (float)(ty + 1) * th }
                };

                c2Manifold manifold = {0};
                if (col->type == COLLISION_REC)
                {
                    c2AABB ent_box = { .min = { min_x, min_y }, .max = { max_x, max_y } };
                    c2AABBtoAABBManifold(ent_box, tile_box, &manifold);
                }
                else
                {
                    float r = col->size.x * 0.5f;
                    c2Circle ent_circle = {
                        .p = { pos->x + col->offsets.x + r, pos->y + col->offsets.y + r },
                        .r = r
                    };
                    c2CircletoAABBManifold(ent_circle, tile_box, &manifold);
                }

                if (manifold.count > 0)
                {
                    float depth = manifold.depths[0];
                    c2v n = manifold.n;

                    pos->x -= n.x * depth;
                    pos->y -= n.y * depth;
                    min_x -= n.x * depth; min_y -= n.y * depth;
                    max_x -= n.x * depth; max_y -= n.y * depth;

                    if (vel)
                    {
                        if (n.x != 0.0f && (vel->vx * n.x > 0.0f)) vel->vx = 0.0f;
                        if (n.y != 0.0f && (vel->vy * n.y > 0.0f)) vel->vy = 0.0f;
                    }
                }
            }
        }
    }
}