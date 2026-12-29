#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include <room.h>
#include <extra/room_extra.h>

#include <utils.h>
#include <entity.h>
#include <drawpool.h>
#include <windowctx.h>
#include <utils.h>

#define CS_ROOM_SEPERATOR '|'

#define CS_HEADER_TILEMAP   "TILEMAP:"
#define CS_HEADER_COLLISION "COLLISION:"
#define CS_HEADER_ENTITY    "ENTITY:"
#define CS_HEADER_DRAWITEM  "DRAWITEM:"

/*
  (extra)

  ================================
  ==                            ==
  == FILE READING STUFF I GUESS ==
  ==                            ==
  ================================
*/

CS_Bool CS_get_header(FILE* file, char* header) {
    rewind(file);

    CS_Bool found = CS_False;
    char buffer[256];
    while (fgets(buffer, 256, file)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (strcmp(buffer, header) == 0) {
            found = CS_True;
            break;
        }
    }

    return found;
}

void CS_read_file(
        FILE* file,
        int* output_arr,
        int arr_size
) {
    int buffer_idx = 0;
    int tile_idx   = 0;

    char buffer[4];
    int c;
    while ((c = fgetc(file)) != EOF && tile_idx < arr_size) {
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

        if (buffer_idx >= (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a tileset with over 999 tiles man\n");
            exit(1);
        }


        buffer[buffer_idx] = c;
        buffer_idx++;
    }
}

/*
  (extra)

  ==================
  ==              ==
  == MAP CREATORS ==
  ==              ==
  ==================
*/


CS_TileMap* CS_create_tilemap(CS_RoomContext* ctx, FILE* room_file) {
    if (CS_get_header(room_file, CS_HEADER_TILEMAP) == CS_False) {
        printf("nope bruv");
        exit(1);
    }

    int* tiles = CS_Alloc(sizeof(int) * ctx->tile_arr_size);

    CS_read_file(room_file, tiles, ctx->tile_arr_size);

    CS_TileMap* tilemap = CS_Alloc(sizeof(CS_TileMap));
    tilemap->row_size = ctx->w / ctx->tile_size;
    tilemap->tile_size = ctx->tile_size;
    tilemap->tiles = tiles;
    tilemap->tile_arr_size = ctx->tile_arr_size;

    return tilemap;
}

char** CS_create_draw_item_map(CS_RoomContext* ctx, FILE* room_file) {
    if (CS_get_header(room_file, CS_HEADER_DRAWITEM) == CS_False) {
        printf("nope bravy");
        exit(1);
    }

    int buffer_idx    = 0;
    int path_idx      = 0;

    char buffer[256];
    size_t size  = ctx->tile_arr_size * sizeof(char*);

    char** paths = CS_Alloc(size);
    for (int i = 0; i < ctx->tile_arr_size; i++) paths[i] = NULL;


    int c;
    while ((c = fgetc(room_file)) != EOF && path_idx < ctx->tile_arr_size) {
        if (isspace((char)c)) continue;
        if ((char)c == CS_ROOM_SEPERATOR) {
            if (path_idx > ctx->tile_arr_size) {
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

        if (buffer_idx >= (sizeof(buffer) / sizeof(buffer[0])) - 1) {
            printf("Do you really need a path with over 256 characters man\n");
            exit(1);
        }

        buffer[buffer_idx] = c;
        buffer_idx++;
    }

    return paths;
}

int* CS_create_generic_map(CS_RoomContext* ctx, FILE* room_file, char* header) {
    int* map          = CS_Alloc(ctx->tile_arr_size * sizeof(int));

    if (CS_get_header(room_file, header) == CS_False) {
        printf("nope brav");
        exit(1);
    }

    CS_read_file(room_file, map, ctx->tile_arr_size);

    return map;
}


/*
  (main)

  ==================
  ==              ==
  == ROOM CREATOR ==
  ==              ==
  ==================
*/


CS_Room* CS_CreateRoom(
        CS_RoomContext* room_ctx,
        CS_WindowContext* window_ctx,
        char* filename
) {
    FILE* room_file = CS_OpenFile(filename, "r");
    CS_Room* room   = CS_Alloc(sizeof(CS_Room));

    char line[128];
    fgets(line, sizeof(line) / sizeof(line[0]), room_file);
    line[strcspn(line, "\n")] = '\0';

    if (strcmp("CS_ROOM_FILE", line)) {
        printf("bzzzt! wrong answer\n");
        exit(1);
    }

    fgets(line, sizeof(line) / sizeof(line[0]), room_file);
    line[strcspn(line, "\n")] = '\0';

    SDL_DestroyTexture(room_ctx->tileset);
    room_ctx->tileset = CS_LoadSprite(line, window_ctx);

    int buffer[2];
    CS_read_file(room_file, buffer, sizeof(buffer) / sizeof(buffer[0]));

    room_ctx->w = buffer[0];
    room_ctx->h = buffer[1];

    room->tilemap          = CS_create_tilemap      (room_ctx, room_file);
    room->draw_item_paths  = CS_create_draw_item_map(room_ctx, room_file);
    room->collision_map    = CS_create_generic_map  (room_ctx, room_file, CS_HEADER_COLLISION);
    room->entity_templates = CS_create_generic_map  (room_ctx, room_file, CS_HEADER_ENTITY   );

    CS_CloseFile(room_file);

    return room;
}

/*
  (extra)

  =================
  ==             ==
  == MAP LOADERS ==
  ==             ==
  =================
*/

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


void CS_load_drawitem_map(
        CS_RoomContext*   room_ctx,
        CS_DrawContext*   draw_ctx,
        CS_WindowContext* window_ctx,

        char** draw_item_map,

        CS_DrawItemID* room_drawitems
) {
    for (int i = 0; i < room_ctx->tile_arr_size; i++) {
        if (draw_item_map[i] == NULL) {
            room_drawitems[i] = -1;
            continue;
        }

        SDL_Texture* sprite = CS_LoadSprite(draw_item_map[i], window_ctx);

        int col = i % (room_ctx->w / room_ctx->tile_size);
        int row = i / (room_ctx->w / room_ctx->tile_size);

        SDL_FRect dest_rect = (SDL_FRect) {
            .x = col * room_ctx->tile_size,
            .y = row * room_ctx->tile_size,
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


void CS_load_entity_template_map(
        CS_Game* game,
        CS_RoomContext*   room_ctx,
        CS_DrawContext*   draw_ctx,
        CS_EntityContext* entity_ctx,

        int* entity_templates,
        CS_EntityTemplate* entity_registry,

        CS_EntityID* room_entity_ids
) {
    int n = (room_ctx->w / room_ctx->tile_size);

    for (int i = 0; i < room_ctx->tile_arr_size; i++) {
        if (entity_templates[i] == 0) {
            room_entity_ids[i] = -1;
            continue;
        }

        SDL_FRect dest_rect = (SDL_FRect) {
            .x =      (i % n) * room_ctx->tile_size,
            .y = (int)(i / n) * room_ctx->tile_size,
            .w = -1, .h = -1
        };

        room_entity_ids[i] = CS_EntityCreate(
                game, entity_ctx, draw_ctx,
                &dest_rect, &entity_registry[entity_templates[i]]
        );

    }


    CS_Free(entity_templates);
}

/*
  (extra)

  =================
  ==             ==
  == ROOM LOADER ==
  ==             ==
  =================
*/


void CS_load_room(
        CS_Game*           game,
        CS_RoomContext*    room_ctx,
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_WindowContext*  window_ctx,
        CS_EntityTemplate* entity_registry,

        CS_Room* room,
        SDL_Texture* tileset
) {
    CS_load_tilemap(
            draw_ctx,
            room->tilemap,
            tileset,
            room_ctx->current_room->room_tile_drawitems
    );

    if (entity_registry) {
        CS_load_entity_template_map(
                game, room_ctx, draw_ctx, entity_ctx,
                room->entity_templates, entity_registry,
                room_ctx->current_room->room_entities
        );
    }

    CS_load_drawitem_map(
            room_ctx,
            draw_ctx,
            window_ctx,
            room->draw_item_paths,
            room_ctx->current_room->room_drawitems
    );

    int n = (room_ctx->w / room_ctx->tile_size);
    for (int i = 0; i < room_ctx->tile_arr_size; i++) {
        if (room->collision_map[i] == CS_True) {
            SDL_FRect dest_rect = (SDL_FRect) {
                .x =      (i % n) * room_ctx->tile_size,
                .y = (int)(i / n) * room_ctx->tile_size,
                .w = room_ctx->tile_size, .h = room_ctx->tile_size
            };

            room_ctx->current_room->collisions[i] = dest_rect;
        } else {
            room_ctx->current_room->collisions[i] = (SDL_FRect) { 0 };
        }
    }

    CS_Free(room->collision_map);
    CS_Free(room);
}

void CS_unload_room(
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_RoomContext*    room_ctx
) {
    for (int i = 0; i < room_ctx->tile_arr_size; i++) {
        if (room_ctx->current_room->room_entities[i] != -1) {
            CS_EntityRemove(
                    entity_ctx,
                    draw_ctx,
                    room_ctx->current_room->room_entities[i]
            );
        }

        if (room_ctx->current_room->room_drawitems[i] != -1) {
            CS_DrawPoolRemove(draw_ctx, room_ctx->current_room->room_drawitems[i]);
        }

        if (room_ctx->current_room->room_tile_drawitems[i] != -1) {
            CS_DrawPoolRemove(draw_ctx, room_ctx->current_room->room_tile_drawitems[i]);
        }
    }
}

void CS_ChangeRoom(CS_RoomContext* room_ctx, CS_Room* next_room) {
    room_ctx->next_room           = next_room;
    room_ctx->room_change_pending = CS_True;
}


CS_Room* CS_create_room_from_file(
        CS_RoomContext* room_ctx,
        CS_WindowContext* window_ctx,
        FILE* room_file
) {
    CS_Room* room   = CS_Alloc(sizeof(CS_Room));

    char line[128];
    fgets(line, sizeof(line) / sizeof(line[0]), room_file);
    line[strcspn(line, "\n")] = '\0';

    if (strcmp("CS_ROOM_FILE", line)) {
        printf("bzzzt! wrong answer\n");
        exit(1);
    }

    fgets(line, sizeof(line) / sizeof(line[0]), room_file);
    line[strcspn(line, "\n")] = '\0';

    SDL_DestroyTexture(room_ctx->tileset);
    room_ctx->tileset = CS_LoadSprite(line, window_ctx);

    int buffer[2];
    CS_read_file(room_file, buffer, sizeof(buffer) / sizeof(buffer[0]));

    room_ctx->w = buffer[0];
    room_ctx->h = buffer[1];

    room->tilemap          = CS_create_tilemap      (room_ctx, room_file);
    room->draw_item_paths  = CS_create_draw_item_map(room_ctx, room_file);
    room->collision_map    = CS_create_generic_map  (room_ctx, room_file, CS_HEADER_COLLISION);
    room->entity_templates = CS_create_generic_map  (room_ctx, room_file, CS_HEADER_ENTITY   );

    return room;
};
