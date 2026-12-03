#ifndef __CS_ROOM__
#define __CS_ROOM__

#include <SDL2/SDL.h>

#include "windowctx.h"
#include "drawitem.h"

typedef struct {
    int count;
    SDL_Texture** textures;
} CS_TileSet;

typedef struct {
    int row_size;
    int tile_size;
    int tile_arr_size;

    int* tiles;
    int* tile_draw_pool_ids;
} CS_TileMap;

typedef struct {
    int tile_size;
    int w;
    int h;
} CS_TileMapConfig;

CS_TileSet* CS_CreateTileset(char *filename, CS_WindowContext* window_ctx);
CS_TileMap* CS_CreateTileMap(char* filename, CS_TileMapConfig* cfg);

void CS_DestroyTilemap(CS_TileMap* tilemap, CS_DrawContext* draw_ctx);
void CS_DestroyTileset(CS_TileSet* tileset);

void CS_DrawPoolLoadTilemap(
        CS_TileMap* tilemap,
        CS_TileSet* tileset,
        CS_DrawContext* draw_ctx,
        int window_w
);

#endif
