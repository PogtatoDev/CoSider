#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <room.h>

#include <utils.h>
#include <entity.h>
#include <drawpool.h>
#include <stdio.h>
#include <windowctx.h>
#include <utils.h>

#define CS_ROOM_SEPERATOR '|'

#define CS_HEADER_TILEMAP   "TILEMAP:"
#define CS_HEADER_COLLISION "COLLISION:"
#define CS_HEADER_ENTITY    "ENTITY:"
#define CS_HEADER_DRAWITEM  "DRAWITEM:"

void CS_get_header(FILE* file, char* header) {
    rewind(file);

    char buffer[256];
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
        if (buffer_idx >= (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a tileset with over 999 tiles man\n");
            exit(1);
        }

        if (isspace((char)c)) continue;
        if ((char)c == CS_ROOM_SEPERATOR) {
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

CS_TileMap* CS_CreateTileMap(FILE* room_file, CS_TileMapConfig* cfg) {
    CS_get_header(room_file, CS_HEADER_TILEMAP);

    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    int* tiles = CS_Alloc(sizeof(int) * tile_arr_size);

    CS_read_file(room_file, tiles, tile_arr_size);

    CS_TileMap* tilemap = CS_Alloc(sizeof(CS_TileMap));
    tilemap->row_size = cfg->w / cfg->tile_size;
    tilemap->tile_size = cfg->tile_size;
    tilemap->tiles = tiles;
    tilemap->tile_arr_size = tile_arr_size;

    return tilemap;
}

int* CS_CreateGenericMap(FILE* room_file, CS_TileMapConfig* cfg, char* header) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    int* map          = CS_Alloc(tile_arr_size * sizeof(int));

    CS_get_header(room_file, header);
    CS_read_file(room_file, map, tile_arr_size);

    return map;
}

char** CS_create_draw_item_map(FILE* room_file, CS_TileMapConfig* cfg) {
    CS_get_header(room_file, CS_HEADER_DRAWITEM);

    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    int buffer_idx    = 0;
    int path_idx      = 0;

    char buffer[256];
    size_t size  = tile_arr_size * sizeof(char*);

    char** paths = CS_Alloc(size);
    for (int i = 0; i < tile_arr_size; i++) paths[i] = NULL;


    int c;
    while ((c = fgetc(room_file)) != EOF && path_idx < tile_arr_size) {
        if (buffer_idx >= (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a path with over 256 characters man\n");
            exit(1);
        }

        if (isspace((char)c)) continue;
        if ((char)c == CS_ROOM_SEPERATOR) {
            if (path_idx > tile_arr_size) {
                printf("woah pal\n");
                exit(1);
            }

            buffer[buffer_idx] = 0;

            if (strcmp(buffer, "n") != 0) {
                paths[path_idx] = CS_Alloc(strlen(buffer) + 1);
                memcpy(paths[path_idx], buffer, strlen(buffer) + 1);
            }

            path_idx++;

            memset(buffer, 0, sizeof(buffer));
            buffer_idx = 0;

            continue;
        }

        buffer[buffer_idx] = c;
        buffer_idx++;
    }

    return paths;
}

CS_Room* CS_CreateRoom(CS_TileMapConfig* cfg, char* filename) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);

    FILE* room_file = CS_OpenFile(filename, "r");
    CS_Room* room   = CS_Alloc(sizeof(CS_Room));

    room->tilemap          = CS_CreateTileMap    (room_file, cfg);
    room->draw_item_paths  = CS_create_draw_item_map(room_file, cfg);
    room->collision_map    = CS_CreateGenericMap (room_file, cfg, CS_HEADER_COLLISION);
    room->entity_templates = CS_CreateGenericMap (room_file, cfg, CS_HEADER_ENTITY);

    CS_CloseFile(room_file);

    return room;
}

void CS_load_drawitems(
        CS_DrawContext*   draw_ctx,
        CS_WindowContext* window_ctx,

        CS_TileMapConfig* cfg,
        char** draw_item_map,

        CS_DrawItemID* room_drawitems
) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);

    for (int i = 0; i < tile_arr_size; i++) {
        if (draw_item_map[i] == NULL) continue;
        SDL_Texture* sprite = CS_LoadSprite(draw_item_map[i], window_ctx);

        int col = i % (cfg->w / cfg->tile_size);
        int row = i / (cfg->w / cfg->tile_size);

        SDL_FRect dest_rect = (SDL_FRect) {
            .x = col * cfg->tile_size,
            .y = row * cfg->tile_size,
            .w = -1, .h = -1
        };

        room_drawitems[i] = CS_DrawPoolInsertSprite(
                draw_ctx,
                sprite,
                NULL, &dest_rect,
                2, CS_FLAGS_NONE
        );

        CS_Free(draw_item_map[i]);
    }

    CS_Free(draw_item_map);
}

void CS_load_tilemap(
        CS_DrawContext* draw_ctx,

        CS_TileMap* tilemap,
        SDL_Texture* tileset,

        CS_DrawItemID* tile_draw_item_ids
) {
    if (!tileset) {
        printf("???why are you passing a null tileset\n");
        exit(1);
    }

    int w;
    SDL_QueryTexture(tileset, NULL, NULL, &w, NULL);

    for (int i = 0; i < tilemap->tile_arr_size; i++) {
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

            tile_draw_item_ids[i] = CS_DrawPoolInsertSprite(
                    draw_ctx,
                    tileset,
                    &src_rect,
                    &dest_rect,
                    1, 0
            );
        }
    }

    CS_Free(tilemap->tiles);
    CS_Free(tilemap);
}

void CS_load_entity_templates(
        CS_Game* game,
        CS_DrawContext*   draw_ctx,
        CS_EntityContext* entity_ctx,

        int* entity_templates,
        CS_TileMapConfig* cfg,
        CS_EntityTemplate* entity_registry,

        CS_EntityID* room_entity_ids
) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);
    for (int i = 0; i < tile_arr_size; i++) {
        if (entity_templates[i] == 0) {
            room_entity_ids[i] = -1;
            continue;
        }

        int col = i % (cfg->w / cfg->tile_size);
        int row = i / (cfg->w / cfg->tile_size);

        SDL_FRect dest_rect = (SDL_FRect) {
            .x = col * cfg->tile_size,
            .y = row * cfg->tile_size,
            .w = -1, .h = -1
        };

        room_entity_ids[i] = CS_EntityCreate(
                game, entity_ctx, draw_ctx,
                &dest_rect, CS_FLAGS_NONE, 2,
                &entity_registry[entity_templates[i]],
                NULL
        );

    }


    CS_Free(room_entity_ids);
}

void CS_load_room(
        CS_Game*           game,
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_WindowContext*  window_ctx,
        CS_RoomContext*    room_ctx,
        CS_EntityTemplate* entity_registry,

        CS_Room* room,
        CS_TileMapConfig* cfg,
        SDL_Texture* tileset
) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);

    CS_load_tilemap(
            draw_ctx,
            room->tilemap,
            tileset,
            room_ctx->current_room.room_tile_drawitems
    );

    CS_load_entity_templates(
            game, draw_ctx, entity_ctx,
            room->entity_templates, cfg, entity_registry,
            room_ctx->current_room.room_entities
    );

    CS_load_drawitems(
            draw_ctx,
            window_ctx,
            cfg,
            room->draw_item_paths,
            room_ctx->current_room.room_drawitems
    );

    for (int i = 0; i < tile_arr_size; i++) {
        if (room->collision_map[i] == CS_True) {
            int col = i % (cfg->w / cfg->tile_size);
            int row = i / (cfg->w / cfg->tile_size);

            SDL_FRect dest_rect = (SDL_FRect) {
                .x = col * cfg->tile_size,
                .y = row * cfg->tile_size,
                .w = cfg->tile_size, .h = cfg->tile_size
            };

            room_ctx->current_room.collisions[i] = dest_rect;
        } else {
            room_ctx->current_room.collisions[i] = (SDL_FRect) { 0 };
        }
    }

    CS_Free(room->collision_map);
    CS_Free(room);
}

void CS_unload_room(
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_RoomContext*    room_ctx,
        CS_TileMapConfig*  cfg
) {
    int tile_arr_size = (cfg->h / cfg->tile_size) * (cfg->w / cfg->tile_size);

    for (int i = 0; i < tile_arr_size; i++) {
        if (room_ctx->current_room.room_entities[i] != -1) {
            CS_EntityRemove(entity_ctx, room_ctx->current_room.room_entities[i]);
        }

        if (room_ctx->current_room.room_drawitems[i] != -1) {
            CS_DrawPoolRemove(draw_ctx, room_ctx->current_room.room_drawitems[i]);
        }
    }
}

void CS_ChangeRoom(CS_Room* room, CS_RoomContext* room_ctx) {
    room_ctx->next_room           = room;
    room_ctx->room_change_pending = CS_True;
}
