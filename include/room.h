#ifndef __CS_ROOM__
#define __CS_ROOM__

#include <SDL2/SDL.h>

#include "drawitem.h"

typedef struct {
    int row_size;
    int tile_arr_size;
    int tile_size;

    int* tiles;
    int* tile_draw_pool_ids;
} CS_TileMap;

typedef struct {
    int tile_size;
    int w;
    int h;
} CS_TileMapConfig;

typedef struct {
    CS_TileMap tilemap;

    int* collision_map;
    int* entity_templates;

    char** draw_item_paths;
} CS_Room;

CS_TileMap* CS_CreateTileMap(FILE* room_file, CS_TileMapConfig* cfg);
void CS_DestroyTileMap(CS_TileMap* tilemap, CS_DrawContext* draw_ctx);

int* CS_CreateCollisionMap(FILE* room_file, CS_TileMapConfig* cfg);

void CS_DrawPoolLoadTilemap(
        CS_TileMap* tilemap,
        SDL_Texture* tileset,
        CS_DrawContext* draw_ctx
);

#endif
