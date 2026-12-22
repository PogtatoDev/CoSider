#ifndef __CS_ROOM__
#define __CS_ROOM__

#include <SDL2/SDL.h>
#include <SDL2/SDL_render.h>

#include "entity.h"
#include "drawitem.h"
#include "windowctx.h"

typedef struct CS_Game CS_Game;

typedef struct {
    int row_size;
    int tile_arr_size;
    int tile_size;

    int* tiles;
} CS_TileMap;

typedef struct {
    CS_TileMap* tilemap;

    int* collision_map;
    int* entity_templates;
    char** draw_item_paths;
} CS_Room;

typedef struct {
    CS_DrawItemID* room_drawitems;
    CS_DrawItemID* room_tile_drawitems;
    CS_EntityID*   room_entities;
    SDL_FRect*     collisions;
} CS_LoadedRoom;

typedef struct {
    CS_LoadedRoom* current_room;
    CS_Room* next_room;
    SDL_Texture* tileset;
    CS_Bool  room_change_pending;

    int tile_size;
    int tile_arr_size;
    int w;
    int h;
} CS_RoomContext;

CS_Room* CS_CreateRoom(
        CS_RoomContext* room_ctx,
        CS_WindowContext* window_ctx,
        char* filename
);

void CS_ChangeRoom    (CS_RoomContext* ctx, CS_Room* next_room);

#endif
