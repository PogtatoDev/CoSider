#include "entity.h"
#include "utils.h"
#include <SDL2/SDL_render.h>
#include <drawpool.h>
#include <engine.h>

#define WINDOW_W   1280
#define WINDOW_H   960
#define CELL_SIZE  40
#define COLUMNS    (WINDOW_W / CELL_SIZE)
#define ROWS       (WINDOW_H / CELL_SIZE)
#define CELL_N     (COLUMNS * ROWS)

typedef struct {
    CS_DrawItemID*** cells;
    CS_TileSet* tileset;

    CS_EntityID entity_id;
    int current_tile;
} CellHandler;

CS_DrawItemID** create_rows(CS_DrawContext* ctx, int window_width) {
    CS_DrawItemID** rows = CS_Alloc(ROWS * sizeof(CS_DrawItemID*));

    for (int i = 0; i < ROWS; i++) {
        float y;

        if (i < 1) y = 0;
        else       y = CS_DrawPoolGetItemFromID(ctx, *(rows[i - 1]))->rect.y + CELL_SIZE;

        SDL_FRect rect = (SDL_FRect) {
            .x = 0,
            .y = y,
            .w = window_width,
            .h = 2
        };

        CS_DrawItemID id = CS_DrawPoolInsertRect(ctx, &rect, (SDL_Color) { 255, 255, 255, 255 }, -1, 0);
        rows[i] = &CS_DrawPoolGetItemFromID(ctx, id)->id;
    }

    return rows;
}

CS_DrawItemID** create_columns(CS_DrawContext* ctx, int window_height) {
    CS_DrawItemID** columns = CS_Alloc(COLUMNS * sizeof(CS_DrawItemID*));

    for (int i = 0; i < COLUMNS; i++) {
        float x;

        if (i < 1) x = 0;
        else       x = CS_DrawPoolGetItemFromID(ctx, *(columns[i - 1]))->rect.x + CELL_SIZE;

        SDL_FRect rect = (SDL_FRect) {
            .x = x,
            .y = 0,
            .w = 2,
            .h = window_height
        };

        CS_DrawItemID id = CS_DrawPoolInsertRect(ctx, &rect, (SDL_Color) { 255, 255, 255, 255 }, -1, 0);
        columns[i] = &CS_DrawPoolGetItemFromID(ctx, id)->id;
    }

    return columns;
}

CS_DrawItemID** create_cells(CS_DrawContext* ctx) {
    CS_DrawItemID** cells = CS_Alloc(CELL_N * sizeof(CS_DrawItemID*));

    for (int i = 0; i < CELL_N; i++) {
        SDL_FRect rect = (SDL_FRect) {
            .x =      (i % COLUMNS) * CELL_SIZE,
            .y = (int)(i / COLUMNS) * CELL_SIZE,
            .h = CELL_SIZE,
            .w = CELL_SIZE
        };


        CS_DrawItemID id = CS_DrawPoolInsertRect(ctx, &rect, (SDL_Color) { 0 }, -1, 0);
        cells[i] = &CS_DrawPoolGetItemFromID(ctx, id)->id;
    }

    return cells;
}

int position_to_index(SDL_Point position) {
    int cell_x = (int)(position.x / CELL_SIZE);
    int cell_y = (int)(position.y / CELL_SIZE);
    return cell_y * COLUMNS + cell_x;
}

void cell_handler_update(CS_ENTITY_UPDATE_ARGS) {
    CellHandler* owner = (CellHandler*)base->owner;

    int hover_idx = position_to_index(game->window_ctx.mouse_pos);
    CS_DrawItemID* cell_id = *(owner->cells)[hover_idx];
    CS_DrawItem* cell = CS_DrawPoolGetItemFromID(&(game->draw_ctx), *cell_id);

    if (CS_IsMouseButtonDown(game->mouse_state, SDL_BUTTON_LMASK)) {
        printf("hi\n");
    }

    // if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
    //     board[hover_idx]->tile_n = current_tile_n;
    //     board[hover_idx]->label.setString(
    //         std::to_string(board[hover_idx]->tile_n));
    // } else if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right)) {
    //     board[hover_idx]->tile_n = 0;
    //     board[hover_idx]->label.setString(
    //         std::to_string(board[hover_idx]->tile_n));
    // }
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("usage: %s <tileset file>\n", argv[0]);
        exit(1);
    }

    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider Level Editor", 2048, 2048, 0);

    CS_DrawItemID** cells   = create_cells  (&(game->draw_ctx));
    CS_DrawItemID** columns = create_columns(&(game->draw_ctx), game->window_ctx.height);
    CS_DrawItemID** rows    = create_rows   (&(game->draw_ctx), game->window_ctx.width);

    CellHandler* cell_handler = CS_Alloc(sizeof(CellHandler));
    cell_handler->cells = &cells;
    cell_handler->tileset = CS_CreateTileset(argv[1], &(game->window_ctx));

    cell_handler->entity_id = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            NULL, NULL, 0, 0, 0,
            NULL, cell_handler_update, cell_handler
    );

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
