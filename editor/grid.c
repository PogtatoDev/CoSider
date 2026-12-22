#ifndef __EDITOR_GRID__
#define __EDITOR_GRID__

#include <engine.h>
#include <drawpool.h>

#include "global_variables.h"

CS_DrawItemID* create_rows(CS_DrawContext* ctx, int window_width) {
    CS_DrawItemID* rows = CS_Alloc(ROWS * sizeof(CS_DrawItemID));

    for (int i = 0; i < ROWS; i++) {
        float y;

        if (i < 1) y = 0;
        else       y = CS_DrawPoolGetItemFromID(ctx, rows[i - 1])->rect.y + TILE_SIZE;

        SDL_FRect rect = (SDL_FRect) {
            .x = 0,
            .y = y,
            .w = window_width,
            .h = 1
        };

        rows[i] = CS_DrawPoolInsertRect(ctx, &rect, (SDL_Color) { 255, 255, 255, 255 }, -1, 0);
    }

    return rows;
}

CS_DrawItemID* create_columns(CS_DrawContext* ctx, int window_height) {
    CS_DrawItemID* columns = CS_Alloc(COLUMNS * sizeof(CS_DrawItemID));

    for (int i = 0; i < COLUMNS; i++) {
        float x;

        if (i < 1) x = 0;
        else       x = CS_DrawPoolGetItemFromID(ctx, columns[i - 1])->rect.x + TILE_SIZE;

        SDL_FRect rect = (SDL_FRect) {
            .x = x,
            .y = 0,
            .w = 1,
            .h = window_height
        };

        columns[i] = CS_DrawPoolInsertRect(ctx, &rect, (SDL_Color) { 255, 255, 255, 255 }, -1, 0);
    }

    return columns;
}

#endif
