#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <room.h>
#include <drawpool.h>
#include <stdio.h>
#include <windowctx.h>
#include <utils.h>

#define CS_TILEMAP_SEPERATOR '-'

#define CS_HEADER_TILEMAP   "TILEMAP:"
#define CS_HEADER_COLLISION "COLLISION:"
#define CS_HEADER_ENTITY    "ENTITY:"
#define CS_HEADER_DRAWITEM  "DRAWITEM:"

void CS_get_header(FILE* file, char* header) {
    char buffer[256];
    rewind(file);

    while (fgets(buffer, 256, file)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, header) == 0) break;
    }
}

void CS_read_file(FILE* file, int* output_arr, int arr_size) {
    int buffer_idx = 0;
    int tile_idx   = 0;

    char buffer[4];
    int c;
    while ((c = fgetc(file)) != EOF && tile_idx < arr_size) {
        if (buffer_idx > (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a tileset with over 999 tiles man\n");
            exit(1);
        }

        if ((char)c == CS_TILEMAP_SEPERATOR) {
            if (tile_idx > arr_size) {
                printf("woah pal\n");
                exit(1);
            }

            buffer[buffer_idx] = 0;

            output_arr[tile_idx] = atoi(buffer);
            tile_idx++;

            memset(buffer, 0, sizeof(buffer));
            buffer_idx = 0;

            continue;
        }

        buffer[buffer_idx] = c;
        buffer_idx++;
    }
}

CS_TileMap* CS_CreateTileMap(char* filename, CS_TileMapConfig* cfg) {
    FILE* tilemap_file = CS_OpenFile(filename, "r");
    CS_get_header(tilemap_file, CS_HEADER_TILEMAP);

    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    int* tiles = CS_Alloc(sizeof(int) * tile_arr_size);

    CS_read_file(tilemap_file, tiles, tile_arr_size);

    CS_CloseFile(tilemap_file);

    CS_TileMap* tilemap = CS_Alloc(sizeof(CS_TileMap));
    tilemap->row_size = cfg->w / cfg->tile_size;
    tilemap->tile_size = cfg->tile_size;
    tilemap->tiles = tiles;
    tilemap->tile_arr_size = tile_arr_size;
    tilemap->tile_draw_pool_ids = CS_Alloc(sizeof(int) * tilemap->tile_arr_size);

    return tilemap;
}

void CS_DestroyTilemap(
        CS_TileMap* tilemap,
        CS_DrawContext* draw_ctx
) {
    for (int i = 0; i < tilemap->tile_arr_size; i++) {
        CS_DrawPoolRemove(draw_ctx, tilemap->tile_draw_pool_ids[i]);
    }

    CS_Free(tilemap->tiles);
    CS_Free(tilemap->tile_draw_pool_ids);
    CS_Free(tilemap);
}

void CS_DrawPoolLoadTilemap(
        CS_TileMap* tilemap,
        SDL_Texture* tileset,
        CS_DrawContext* draw_ctx
) {
    if (!tileset) {
        printf("???why are you passing a null tileset\n");
        exit(1);
    }

    int w;
    SDL_QueryTexture(tileset, NULL, NULL, &w, NULL);

    printf("tilemap->tile_size = %d", tilemap->tile_size);

    for (int i = 0; i < tilemap->tile_arr_size; i++) {
        tilemap->tile_draw_pool_ids[i] = -1;
        SDL_FRect dest_rect = (SDL_FRect) {
            .x =      (i % tilemap->row_size) * tilemap->tile_size,
            .y = (int)(i / tilemap->row_size) * tilemap->tile_size,
            .w = tilemap->tile_size,
            .h = tilemap->tile_size
        };

        if (tilemap->tiles[i]) {
            SDL_Rect src_rect = (SDL_Rect) {
                .x = (((tilemap->tiles[i] - 1) % (w / tilemap->tile_size)) * tilemap->tile_size),
                .y = (((tilemap->tiles[i] - 1) / (w / tilemap->tile_size)) * tilemap->tile_size),
                .w = tilemap->tile_size,
                .h = tilemap->tile_size,
            };

            tilemap->tile_draw_pool_ids[i] = CS_DrawPoolInsertSprite(
                    draw_ctx,
                    tileset,
                    &src_rect,
                    &dest_rect,
                    1, 0
            );
        }
    }
}

int* CS_CreateCollisionMap(char* filename, CS_TileMapConfig* cfg) {
    int tile_arr_size    = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    int* collisions      = CS_Alloc(tile_arr_size * sizeof(int));
    FILE* collision_file = CS_OpenFile(filename, "r");

    CS_get_header(collision_file, CS_HEADER_COLLISION);
    CS_read_file(collision_file, collisions, tile_arr_size);

    CS_CloseFile(collision_file);

    return collisions;
}

