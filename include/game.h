#ifndef __CS_GAME__
#define __CS_GAME__

#include "utils.h"
#include "windowctx.h"
#include "drawitem.h"
#include "entity.h"
#include "room.h"

typedef struct CS_Game {
    CS_WindowContext window_ctx;
    CS_DrawContext   draw_ctx;
    CS_EntityContext entity_ctx;
    CS_RoomContext   room_ctx;

    CS_EntityTemplate* entity_registry;

    uint8_t keys_now   [SDL_NUM_SCANCODES];
    uint8_t keys_notnow[SDL_NUM_SCANCODES];

    int mouse_state;

    CS_Bool is_open;
} CS_Game;

#endif
