#ifndef __CS_ROOM_EXTRA__
#define __CS_ROOM_EXTRA__

#include <SDL2/SDL.h>
#include "../room.h"
#include "windowctx.h"

#include <stdio.h>

#define CS_ROOM_SEPERATOR '|'

#define CS_HEADER_TILEMAP   "TILEMAP:"
#define CS_HEADER_COLLISION "COLLISION:"
#define CS_HEADER_ENTITY    "ENTITY:"
#define CS_HEADER_DRAWITEM  "DRAWITEM:"

CS_Bool CS_get_header(FILE* file, char* header);
void    CS_read_file (FILE* file, int* output_arr, int arr_size);

CS_TileMap* CS_create_tilemap (CS_RoomContext* ctx, FILE* room_file);
char** CS_create_draw_item_map(CS_RoomContext* ctx, FILE* room_file);
int* CS_create_generic_map    (CS_RoomContext* ctx, FILE* room_file, char* header);

void CS_load_tilemap(
        CS_DrawContext* draw_ctx,

        CS_TileMap* tilemap,
        SDL_Texture* tileset,

        CS_DrawItemID* tile_draw_item_ids
);

void CS_load_drawitem_map(
        CS_RoomContext*   room_ctx,
        CS_DrawContext*   draw_ctx,
        CS_WindowContext* window_ctx,
        char** draw_item_map,

        CS_DrawItemID* room_drawitems
);


void CS_load_entity_template_map(
        CS_Game* game,
        CS_RoomContext*   room_ctx,
        CS_DrawContext*   draw_ctx,
        CS_EntityContext* entity_ctx,

        int* entity_templates,
        CS_EntityTemplate* entity_registry,

        CS_EntityID* room_entity_ids
);

void CS_load_room(
        CS_Game*           game,
        CS_RoomContext*    room_ctx,
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_WindowContext*  window_ctx,

        CS_EntityTemplate* entity_registry,

        CS_Room* room,
        SDL_Texture* tileset
);

void CS_unload_room(
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_RoomContext*    room_ctx
);

CS_Room* CS_create_room_from_file(
        CS_RoomContext* room_ctx,
        CS_WindowContext* window_ctx,
        FILE* file
);


#endif
