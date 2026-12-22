#ifndef __CS_ROOM__
#define __CS_ROOM__

#include <SDL2/SDL.h>

#include "entity.h"
#include "drawitem.h"

typedef struct CS_Game CS_Game;

typedef struct {
    int row_size;
    int tile_arr_size;
    int tile_size;

    int* tiles;
} CS_TileMap;

typedef struct {
    CS_TileMap* tilemap;
    SDL_Texture* tileset;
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
    CS_Bool  room_change_pending;

    int tile_size;
    int tile_arr_size;
    int w;
    int h;
} CS_RoomContext;

CS_Room* CS_CreateRoom(CS_RoomContext* ctx, char* filename);
void CS_ChangeRoom    (CS_RoomContext* ctx, CS_Room* next_room);

#endif
