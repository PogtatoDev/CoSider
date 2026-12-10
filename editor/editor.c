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
int TILE_SIZE;
int COLUMNS;
int ROWS;
int TILE_N;

typedef enum {
    EDITOR_MODE_TILE,
    EDITOR_MODE_COLLISION,
    EDITOR_MODE_ENTITY,
    EDITOR_MODE_DRAWITEM,
} EDITOR_MODE;

typedef struct {
    CS_DrawItemID id;
    int n;
} Tile;

typedef struct {
    CS_EntityID entity_id;
    CS_EntityID tile_display;

    Tile* tiles;
    FILE* output_file;

    int tileset_width;
    int current_n;
} CellHandler;

typedef struct {
    Tile* tile;

    char* sprite_path;
    char* entity_name;

    CS_Bool collision;
} Cell;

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

Cell* load_file(char* filename) {
    Cell* cells = CS_Alloc(TILE_N * sizeof(Cell));
    CS_TileMap* tilemap = CS_CreateTileMap(filename, &(CS_TileMapConfig) { 1, 0, 0 } );

    /* ===  create tiles  === */
    for (int i = 0; i < TILE_N; i++) cells[i].tile = malloc(sizeof(Tile));

    if (tilemap == NULL) {
        for (int i = 0; i < TILE_N; i++) {
            SDL_FRect dest_rect = (SDL_FRect) {
                .x =      (i % COLUMNS) * TILE_SIZE,
                .y = (int)(i / COLUMNS) * TILE_SIZE,
                .w = TILE_SIZE,
                .h = TILE_SIZE
            };

            SDL_Rect src_rect = (SDL_Rect) {
                .x = 0, .y = 0,
                .w = TILE_SIZE, .h = TILE_SIZE
            };


            tiles[i].n  = 0;
            tiles[i].id = CS_DrawPoolInsertSprite(ctx, tileset, &src_rect, &dest_rect, 1, 0);
        }
    } else {
        for (int i = 0; i < TILE_N; i++) {
            SDL_FRect dest_rect = (SDL_FRect) {
                .x =      (i % COLUMNS) * TILE_SIZE,
                .y = (int)(i / COLUMNS) * TILE_SIZE,
                .w = TILE_SIZE,
                .h = TILE_SIZE
            };

            SDL_Rect src_rect = get_src_rect_from_n(tilemap->tiles[i], tileset_width);
            tiles[i].n  = tilemap->tiles[i];

            tiles[i].id = CS_DrawPoolInsertSprite(ctx, tileset, &src_rect, &dest_rect, 1, 0);
        }

        CS_DestroyTilemap(tilemap, ctx);
    }

    return tiles;
}

void load_tile_on_tile(CS_DrawContext* ctx, Tile* tile, int tileset_width) {
    CS_DrawItem* tile_draw_item = CS_DrawPoolGetItemFromID(ctx, tile->id);
    tile_draw_item->src_rect = get_src_rect_from_n(tile->n, tileset_width);
}
void save_to_file(FILE* output_file, Tile* tiles) {
    rewind(output_file);
    fprintf(output_file, "TILEMAP");

    fprintf(output_file, "%d", tiles[0].n);
    for (int i = 1; i < TILE_N; i++) {
        fputc('-', output_file);
        if (i % COLUMNS == 0) fputc('\n', output_file);
        fprintf(output_file, "%d", tiles[i].n);
    }

    fflush(output_file);
}

CS_DrawItem* getthefuckingtiledisplayohmygod(
        CS_EntityContext* entity_ctx,
        CS_DrawContext* draw_ctx,
        CS_EntityID tile_display_id
) {
    CS_EntityBase* tile_display_entity = CS_EntityGetFromID(entity_ctx, tile_display_id);
    CS_DrawItem* tile_display_drawitem = CS_DrawPoolGetItemFromID(draw_ctx, tile_display_entity->draw_item_id);

    return tile_display_drawitem;
}

void cell_handler_update(CS_ENTITY_UPDATE_ARGS) {
    CellHandler* owner = (CellHandler*)base->owner;

    int hover_idx = position_to_index(game->window_ctx.mouse_pos);
    Tile* tile = &owner->tiles[hover_idx];

    if (CS_IsMouseButtonDown(game->mouse_state, SDL_BUTTON_LMASK)) {
        tile->n = owner->current_n;
        load_tile_on_tile(&(game->draw_ctx), tile, owner->tileset_width);
    }

    if (CS_IsKeyPressed(game->keys_now, game->keys_notnow, SDL_SCANCODE_K)) {
        owner->current_n++;

        CS_EntityBase* tile_display_entity = CS_EntityGetFromID(&(game->entity_ctx), owner->tile_display);
        CS_DrawItem* tile_display_drawitem = CS_DrawPoolGetItemFromID(&(game->draw_ctx), tile_display_entity->draw_item_id);

        tile_display_drawitem->src_rect = get_src_rect_from_n(owner->current_n, owner->tileset_width);
    }

    if (CS_IsKeyPressed(game->keys_now, game->keys_notnow, SDL_SCANCODE_J)) {
        owner->current_n--;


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

    TILE_SIZE = atoi(argv[3]);
    COLUMNS   = atoi(argv[4]);
    ROWS      = atoi(argv[5]);

    WINDOW_W = COLUMNS * TILE_SIZE;
    WINDOW_H = ROWS    * TILE_SIZE;

    TILE_N   = COLUMNS * ROWS;

    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider Level Editor", TILE_N + 1024, 256, 1, 144);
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

    Tile* tiles = create_tiles(&(game->draw_ctx), tileset, tilemap, w);

    CS_DrawItemID* columns = create_columns(&(game->draw_ctx), game->window_ctx.height);
    CS_DrawItemID* rows    = create_rows   (&(game->draw_ctx), game->window_ctx.width);

    TileHandler* tile_handler = CS_Alloc(sizeof(TileHandler));
    tile_handler->tiles     = tiles;
    tile_handler->current_n = 0;
    tile_handler->entity_id = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            NULL, NULL, 0, 0, 0,
            NULL, tile_handler_update, tile_handler
    );
    tile_handler->tileset_width = w;
    tile_handler->output_file   = output_file;
    tile_handler->tile_display  = CS_EntityCreate(
            game,
            &(game->entity_ctx),
            &(game->draw_ctx),
            tileset,
            &(SDL_FRect) {
                .x = 0, .y = 0,
                .w = 1.5 * TILE_SIZE, .h = 1.5 * TILE_SIZE
            },

            CS_DRAWITEM_ALWAYS_ON_TOP, 0, -1,
            NULL, NULL, tile_handler
    );

    CS_EntityBase* tile_display_entity = CS_EntityGetFromID(&(game->entity_ctx), tile_handler->tile_display);
    CS_DrawPoolGetItemFromID(&(game->draw_ctx), tile_display_entity->draw_item_id)->flags |= CS_DRAWITEM_HAS_SRC_RECT;

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
