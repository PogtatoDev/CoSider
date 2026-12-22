#ifndef __EDITOR_UTILS__
#define __EDITOR_UTILS__

#include <engine.h>
#include "global_variables.h"
#include "structs.h"

int position_to_index(SDL_Point position) {
    int tile_x = (int)(position.x / TILE_SIZE);
    int tile_y = (int)(position.y / TILE_SIZE);
    return tile_y * COLUMNS + tile_x;
}

SDL_Rect get_src_rect_from_n(int n, int tileset_width) {
    SDL_Rect output;
    if (n == 0) {
        output = (SDL_Rect) {
            .x = 0,
            .y = 0,
            .w = TILE_SIZE,
            .h = TILE_SIZE,
        };
    } else {
        int a = n - 1;
        int b = tileset_width / TILE_SIZE;
        int c = TILE_SIZE;

        output = (SDL_Rect) {
            .x = (a % b) * c,
            .y = (a / b) * c,
            .w = TILE_SIZE,
            .h = TILE_SIZE,
        };
    }

    return output;
}

void load_tile_on_tile(CS_DrawContext* ctx, Tile* tile, int tileset_width) {
    CS_DrawItem* tile_draw_item = CS_DrawPoolGetItemFromID(ctx, tile->id);
    if (tile_draw_item == NULL) {
        printf("hoi lad\n");
        exit(1);
    }

    tile_draw_item->src_rect = get_src_rect_from_n(tile->n, tileset_width);
}

#endif
