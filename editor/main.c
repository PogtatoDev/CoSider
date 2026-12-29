#include <SDL2/SDL_render.h>
#include <drawpool.h>
#include <engine.h>
#include <stdio.h>
#include <extra/room_extra.h>

#include "room.h"
#include "structs.h"
#include "global_variables.h"
#include "grid.c"
#include "utils.c"

#define KEY_PRESSED(key) CS_IsKeyPressed(game->window_ctx.keys_now, game->window_ctx.keys_notnow, key)

typedef enum {
    TEMPLATE_CELL_HANDLER,
    TEMPLATE_TILE_DISPLAY
} template_idxs;

CS_EntityTemplate entity_registry[] = {
    [TEMPLATE_CELL_HANDLER] = { 0 },
    [TEMPLATE_TILE_DISPLAY] = { 0 }
};

void save_to_file(FILE* output_file, CellHandler* state) {
    rewind(output_file);
    fprintf(output_file, "CS_ROOM_FILE\n");
    fprintf(output_file, "TILEMAP:\n");

    fprintf(output_file, "%d", state->cells[0].tile.n);
    for (int i = 1; i < TILE_N; i++) {
        fputc('|', output_file);
        if (i % COLUMNS == 0) fputc('\n', output_file);
        fprintf(output_file, "%d", state->cells[i].tile.n);
    }

    fflush(output_file);
}

CS_DrawItem* getthefuckingtiledisplayohmygod(
        CS_EntityContext* entity_ctx,
        CS_DrawContext* draw_ctx,
        CS_EntityID tile_display_id
) {
    CS_Entity* tile_display_entity = CS_EntityGetFromID(entity_ctx, tile_display_id);
    CS_DrawItem* tile_display_drawitem = CS_DrawPoolGetItemFromID(draw_ctx, tile_display_entity->draw_item_id);

    return tile_display_drawitem;
}

void cell_handler_update(CS_ENTITY_UPDATE_ARGS) {
    CellHandler* owner = (CellHandler*)base->owner;

    int hover_idx = position_to_index(game->window_ctx.mouse_pos);
    Cell* cell = &owner->cells[hover_idx];

    if (KEY_PRESSED(SDL_SCANCODE_T)) owner->mode = EDITOR_MODE_TILE;
    if (KEY_PRESSED(SDL_SCANCODE_E)) owner->mode = EDITOR_MODE_ENTITY;
    if (KEY_PRESSED(SDL_SCANCODE_D)) owner->mode = EDITOR_MODE_DRAWITEM;
    if (KEY_PRESSED(SDL_SCANCODE_C)) owner->mode = EDITOR_MODE_COLLISION;

    if (CS_IsMouseButtonDown(game->window_ctx.mouse_state, SDL_BUTTON_LMASK)) {
        switch (owner->mode) {
            case EDITOR_MODE_TILE:
              cell->tile.n = owner->current_n;
              load_tile_on_tile(&(game->draw_ctx), &(cell->tile), owner->tileset_width);
              break;

            case EDITOR_MODE_COLLISION:
              cell->collision = CS_True;
              break;

            case EDITOR_MODE_ENTITY:
              cell->entity_idx = owner->current_n;
              break;

            case EDITOR_MODE_DRAWITEM:
              // hold the phone
              break;
        }
    }

    if (KEY_PRESSED(SDL_SCANCODE_K)) {
        owner->current_n++;

        getthefuckingtiledisplayohmygod(
                &(game->entity_ctx),
                &(game->draw_ctx),
                owner->tile_display
        )->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    }

    if (KEY_PRESSED(SDL_SCANCODE_J)) {
        owner->current_n--;

        getthefuckingtiledisplayohmygod(
                &(game->entity_ctx),
                &(game->draw_ctx),
                owner->tile_display
        )->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    }

    if (KEY_PRESSED(SDL_SCANCODE_S)) {
        // save_to_file(owner);
    }
}

int main(int argc, char** argv) {
    if (argc != 6) {
        printf("usage: %s <tileset file> <tilemap file> <tile size> <columns> <rows>\n", argv[0]);
        exit(1);
    }

    TILE_SIZE = atoi(argv[3]);
    COLUMNS   = atoi(argv[4]);
    ROWS      = atoi(argv[5]);

    WINDOW_W = COLUMNS * TILE_SIZE;
    WINDOW_H = ROWS    * TILE_SIZE;

    TILE_N   = COLUMNS * ROWS;

    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(
            game,
            WINDOW_W,
            WINDOW_H,
            "CoSider Level Editor",
            2048, 1024,
            TILE_SIZE,
            144
    );

    SDL_Texture* tileset = CS_LoadSprite(argv[1], &(game->window_ctx));
    FILE* output_file    = fopen(argv[2], "r+");
    CS_TileMap* tilemap  = NULL;
    // CS_Room* room = NULL;

    if (output_file == NULL) {
        output_file = CS_OpenFile(argv[2], "w+");
    }

    tilemap = CS_create_tilemap(&(game->room_ctx), output_file);
    // room = CS_CreateRoom(&(game->room_ctx), &(game->window_ctx), output_file);
    // this si gonna get updated when i have a full fucking room file okay

    int w;
    SDL_QueryTexture(tileset, NULL, NULL, &w, NULL);

    CS_DrawItemID* columns = create_columns(&(game->draw_ctx), game->window_ctx.height);
    CS_DrawItemID* rows    = create_rows   (&(game->draw_ctx), game->window_ctx.width);

    CellHandler* cell_handler = CS_Alloc(sizeof(CellHandler));
    cell_handler->cells       = CS_Alloc(tilemap->tile_arr_size * sizeof(Cell));

    // load tiles from file
    for (int i = 0; i < TILE_N; i++) {
        cell_handler->cells[i].tile.n = tilemap->tiles[i];
        SDL_Rect src_rect = get_src_rect_from_n(tilemap->tiles[i], w);
        cell_handler->cells[i].tile.id = CS_DrawPoolInsertSprite(
                &(game->draw_ctx), tileset, &src_rect,
                &(SDL_FRect) {
                    .x =       (i * TILE_SIZE) % WINDOW_W,
                    .y = (int)((i * TILE_SIZE) / WINDOW_W) * TILE_SIZE,
                    .w = TILE_SIZE,
                    .h = TILE_SIZE
                }, -1, CS_FLAGS_NONE
        );
    }

    cell_handler->current_n = 0;
    cell_handler->tileset_width = w;
    cell_handler->output_file   = output_file;
    cell_handler->tile_display  = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            &(SDL_FRect) {
                .x = 0, .y = 0,
                .w = 1.5 * TILE_SIZE, .h = 1.5 * TILE_SIZE
            },
            CS_DRAWITEM_HAS_SRC_RECT | CS_DRAWITEM_ALWAYS_ON_TOP,
            -1,
            &(CS_EntityTemplate) { .sprite = tileset },
            cell_handler
    );

    cell_handler->entity_id = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            NULL, CS_FLAGS_NONE, -1,
            &(CS_EntityTemplate) { .update_func = cell_handler_update },
            cell_handler
    );

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
