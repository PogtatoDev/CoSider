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
    int tile_size;
    int w;
    int h;
} CS_TileMapConfig;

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
    CS_LoadedRoom current_room;
    CS_Bool  room_change_pending;
    CS_Room* next_room;
} CS_RoomContext;

CS_Room* CS_CreateRoom(CS_TileMapConfig* cfg, char* filename);

CS_LoadedRoom* CS_LoadRoom(
        CS_Game*           game,
        CS_DrawContext*    draw_ctx,
        CS_EntityContext*  entity_ctx,
        CS_WindowContext*  window_ctx,
        CS_RoomContext*    room_ctx,
        CS_EntityTemplate* entity_registry,

        CS_Room* room,
        CS_TileMapConfig* cfg,
        SDL_Texture* tileset
);
void CS_UnloadRoom(
        CS_DrawContext* draw_ctx,
        CS_EntityContext* entity_ctx,

        CS_LoadedRoom* loaded_room
);

void CS_ChangeRoom(
        CS_Room* room,
        CS_DrawContext* draw_ctx, CS_EntityContext* entity_ctx);

#endif
