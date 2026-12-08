#include "drawitem.h"
#include "entity.h"
#include "room.h"
#include "utils.h"
#include <SDL2/SDL_render.h>
#include <drawpool.h>
#include <engine.h>
#include <stdio.h>

int WINDOW_W;
int WINDOW_H;
int CELL_SIZE;
int COLUMNS;
int ROWS;
int CELL_N;

typedef struct {
    CS_DrawItemID id;
    int n;
} Cell;

typedef struct {
    CS_EntityID entity_id;
    CS_EntityID tile_display;

    Cell* cells;
    FILE* output_file;

    int tileset_width;
    int current_n;
} CellHandler;

CS_DrawItemID* create_rows(CS_DrawContext* ctx, int window_width) {
    CS_DrawItemID* rows = CS_Alloc(ROWS * sizeof(CS_DrawItemID));

    for (int i = 0; i < ROWS; i++) {
        float y;

        if (i < 1) y = 0;
        else       y = CS_DrawPoolGetItemFromID(ctx, rows[i - 1])->rect.y + CELL_SIZE;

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
        else       x = CS_DrawPoolGetItemFromID(ctx, columns[i - 1])->rect.x + CELL_SIZE;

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


int position_to_index(SDL_Point position) {
    int cell_x = (int)(position.x / CELL_SIZE);
    int cell_y = (int)(position.y / CELL_SIZE);
    return cell_y * COLUMNS + cell_x;
}

SDL_Rect get_src_rect_from_n(int n, int tileset_width) {
    SDL_Rect output;
    if (n == 0) {
        output = (SDL_Rect) {
            .x = 0,
            .y = 0,
            .w = CELL_SIZE,
            .h = CELL_SIZE,
        };
    } else {
        int a = n - 1;
        int b = tileset_width / CELL_SIZE;
        int c = CELL_SIZE;

        output = (SDL_Rect) {
            .x = (a % b) * c,
            .y = (a / b) * c,
            .w = CELL_SIZE,
            .h = CELL_SIZE,
        };
    }

    return output;
}

Cell* create_cells(CS_DrawContext* ctx, SDL_Texture* tileset, CS_TileMap* tilemap, int tileset_width) {
    Cell* cells = CS_Alloc(CELL_N * sizeof(Cell));

    if (tilemap == NULL) {
        for (int i = 0; i < CELL_N; i++) {
            SDL_FRect dest_rect = (SDL_FRect) {
                .x =      (i % COLUMNS) * CELL_SIZE,
                .y = (int)(i / COLUMNS) * CELL_SIZE,
                .w = CELL_SIZE,
                .h = CELL_SIZE
            };

            SDL_Rect src_rect = (SDL_Rect) {
                .x = 0, .y = 0,
                .w = CELL_SIZE, .h = CELL_SIZE
            };


            cells[i].n  = 0;
            cells[i].id = CS_DrawPoolInsertSprite(ctx, tileset, &src_rect, &dest_rect, 1, 0);
        }
    } else {
        for (int i = 0; i < CELL_N; i++) {
            SDL_FRect dest_rect = (SDL_FRect) {
                .x =      (i % COLUMNS) * CELL_SIZE,
                .y = (int)(i / COLUMNS) * CELL_SIZE,
                .w = CELL_SIZE,
                .h = CELL_SIZE
            };

            SDL_Rect src_rect = get_src_rect_from_n(tilemap->tiles[i], tileset_width);
            cells[i].n  = tilemap->tiles[i];

            cells[i].id = CS_DrawPoolInsertSprite(ctx, tileset, &src_rect, &dest_rect, 1, 0);
        }

        CS_DestroyTilemap(tilemap, ctx);
    }

    return cells;
}

void load_tile_on_cell(CS_DrawContext* ctx, CellHandler* cell_handler, Cell* cell) {
    CS_DrawItem* cell_draw_item = CS_DrawPoolGetItemFromID(ctx, cell->id);
    cell_draw_item->src_rect = get_src_rect_from_n(cell->n, cell_handler->tileset_width);
}

void load_file(CellHandler* state) {

}

void save_to_file(CellHandler* state) {
    fprintf(state->output_file, "%d", state->cells[0].n);
    for (int i = 1; i < CELL_N; i++) {
        fputc('-', state->output_file);
        if (i % COLUMNS == 0) fputc('\n', state->output_file);
        fprintf(state->output_file, "%d", state->cells[i].n);
    }

    fflush(state->output_file);
}

void cell_handler_update(CS_ENTITY_UPDATE_ARGS) {
    CellHandler* owner = (CellHandler*)base->owner;

    int hover_idx = position_to_index(game->window_ctx.mouse_pos);
    Cell* cell = &owner->cells[hover_idx];

    if (CS_IsMouseButtonDown(game->mouse_state, SDL_BUTTON_LMASK)) {
        cell->n = owner->current_n;
        load_tile_on_cell(&(game->draw_ctx), owner, cell);
    }

    if (CS_IsKeyPressed(game->keys_now, game->keys_notnow, SDL_SCANCODE_K)) {
        owner->current_n++;

        CS_EntityBase* tile_display_entity = CS_EntityGetFromID(&(game->entity_ctx), owner->tile_display);
        CS_DrawItem* tile_display_drawitem = CS_DrawPoolGetItemFromID(&(game->draw_ctx), tile_display_entity->draw_item_id);

        tile_display_drawitem->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    }

    if (CS_IsKeyPressed(game->keys_now, game->keys_notnow, SDL_SCANCODE_J)) {
        owner->current_n--;

        CS_EntityBase* tile_display_entity = CS_EntityGetFromID(&(game->entity_ctx), owner->tile_display);
        CS_DrawItem* tile_display_drawitem = CS_DrawPoolGetItemFromID(&(game->draw_ctx), tile_display_entity->draw_item_id);

        tile_display_drawitem->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    }

    if (CS_IsKeyPressed(game->keys_now, game->keys_notnow, SDL_SCANCODE_S)) {
        save_to_file(owner);
    }
}

int main(int argc, char** argv) {
    if (argc != 6) {
        printf("usage: %s <tileset file> <tilemap file> <tile size> <columns> <rows>\n", argv[0]);
        exit(1);
    }

    CELL_SIZE = atoi(argv[3]);
    COLUMNS   = atoi(argv[4]);
    ROWS      = atoi(argv[5]);

    WINDOW_W = COLUMNS * CELL_SIZE;
    WINDOW_H = ROWS    * CELL_SIZE;

    CELL_N   = COLUMNS * ROWS;

    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider Level Editor", CELL_N + 1024, 256, 1, 144);
    CS_SetTargetFPS(game, 144);

    SDL_Texture* tileset = CS_LoadSprite(argv[1], &(game->window_ctx));
    FILE* output_file    = fopen(argv[2], "r+");
    CS_TileMap* tilemap  = NULL;

    if (output_file == NULL) {
        output_file = CS_OpenFile(argv[2], "w+");
    } else {
        tilemap = CS_CreateTileMap(argv[2], &(game->tilemap_cfg));
    }

    int w;
    SDL_QueryTexture(tileset, NULL, NULL, &w, NULL);

    Cell* cells = create_cells(&(game->draw_ctx), tileset, tilemap, w);

    CS_DrawItemID* columns = create_columns(&(game->draw_ctx), game->window_ctx.height);
    CS_DrawItemID* rows    = create_rows   (&(game->draw_ctx), game->window_ctx.width);

    CellHandler* cell_handler = CS_Alloc(sizeof(CellHandler));
    cell_handler->cells     = cells;
    cell_handler->current_n = 0;
    cell_handler->entity_id = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            NULL, NULL, 0, 0, 0,
            NULL, cell_handler_update, cell_handler
    );
    cell_handler->tileset_width = w;
    cell_handler->output_file   = output_file;
    cell_handler->tile_display  = CS_EntityCreate(
            game,
            &(game->entity_ctx),
            &(game->draw_ctx),
            tileset,
            &(SDL_FRect) {
                .x = 0, .y = 0,
                .w = 1.5 * CELL_SIZE, .h = 1.5 * CELL_SIZE
            },

            CS_DRAWITEM_ALWAYS_ON_TOP, 0, -1,
            NULL, NULL, cell_handler
    );

    CS_EntityBase* tile_display_entity = CS_EntityGetFromID(&(game->entity_ctx), cell_handler->tile_display);
    CS_DrawPoolGetItemFromID(&(game->draw_ctx), tile_display_entity->draw_item_id)->flags |= CS_DRAWITEM_HAS_SRC_RECT;

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
