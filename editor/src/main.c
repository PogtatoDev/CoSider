#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <drawpool.h>
#include <engine.h>
#include <stdio.h>
#include <extra/room_extra.h>

#include "room.h"
#include "structs.h"
#include "global_variables.h"
#include "grid.c"
#include "utils.c"
#include "utils.h"

#define KEY_PRESSED(key) CS_IsKeyPressed(game->window_ctx.keys_now, game->window_ctx.keys_notnow, key)

typedef enum {
    TEMPLATE_EMPTY,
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

void tile_display_ready(CS_ENTITY_READY_ARGS) {
    CellHandler* owner = (CellHandler*)base->owner;
    owner->tile_display = base->id;

    CS_DrawItem* drawitem = CS_DrawPoolGetItemFromID(&(game->draw_ctx), base->draw_item_id);
    drawitem->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    base->dest_rect = (SDL_FRect) {
        .x = 0, .y = 0,
        .w = 1.5 * TILE_SIZE, .h = 1.5 * TILE_SIZE
    };

    printf("hi im the tile display and im ready\n");
    printf("base->id = %d\n", base->id);
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("usage: %s <room file> <tile size>\n", argv[0]);
        exit(1);
    }

    TILE_SIZE = atoi(argv[2]);

    int dimensions[2];
    FILE* output_file = fopen(argv[1], "r+");
    if (output_file == NULL) output_file = CS_OpenFile(argv[1], "w+");
    int c;
    while ((c = fgetc(output_file)) != EOF && c != '\n');
    while ((c = fgetc(output_file)) != EOF && c != '\n');
    CS_read_file(output_file, dimensions, sizeof(dimensions) / sizeof(dimensions[0]));
    rewind(output_file);

    WINDOW_W = dimensions[0];
    WINDOW_H = dimensions[1];
    COLUMNS  = WINDOW_W / TILE_SIZE;
    ROWS     = WINDOW_H / TILE_SIZE;

    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(
            game,
            WINDOW_W,
            WINDOW_H,
            "CoSider Level Editor",
            2048, 1024,
            TILE_SIZE,
            144, entity_registry
    );

    CS_Room* room = CS_create_room_from_file(&(game->room_ctx), &(game->window_ctx), output_file);
    // ~~this si gonna get updated when i have a full fucking room file okay~~
    // it got updated!

    int w;
    SDL_QueryTexture(game->room_ctx.tileset, NULL, NULL, &w, NULL);

    CS_DrawItemID* columns = create_columns(&(game->draw_ctx), game->window_ctx.height);
    CS_DrawItemID* rows    = create_rows   (&(game->draw_ctx), game->window_ctx.width);

    CellHandler* cell_handler = CS_Alloc(sizeof(CellHandler));
    cell_handler->cells       = CS_Alloc(room->tilemap->tile_arr_size * sizeof(Cell));

    entity_registry[TEMPLATE_CELL_HANDLER] = (CS_EntityTemplate) {
        .update_func = cell_handler_update,
        .owner = cell_handler
    };

    entity_registry[TEMPLATE_TILE_DISPLAY] = (CS_EntityTemplate) {
        .ready_func      = tile_display_ready,
        .sprite          = game->room_ctx.tileset,
        .draw_item_flags = CS_DRAWITEM_ALWAYS_ON_TOP | CS_DRAWITEM_HAS_SRC_RECT,
        .owner           = cell_handler
    };

    FILE* editor_file    = CS_OpenFile("editor.entitymap", "r");
    int* editor          = CS_create_generic_map(&(game->room_ctx), editor_file, CS_HEADER_ENTITY);
    CS_CloseFile(editor_file);

    int* temp = CS_Alloc(1024 * 10);
    CS_load_entity_template_map(
            game,
            &(game->room_ctx),
            &(game->draw_ctx),
            &(game->entity_ctx),
            editor, entity_registry, temp
    );
    CS_Free(temp);

    // load tiles from file
    for (int i = 0; i < TILE_N; i++) {
        cell_handler->cells[i].tile.n = room->tilemap->tiles[i];
        SDL_Rect src_rect = get_src_rect_from_n(room->tilemap->tiles[i], w);
        cell_handler->cells[i].tile.id = CS_DrawPoolInsertSprite(
                &(game->draw_ctx), game->room_ctx.tileset, &src_rect,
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

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
