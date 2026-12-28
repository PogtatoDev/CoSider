#ifndef __CS_ENGINE__
#define __CS_ENGINE__

#include <SDL2/SDL.h>
#include "game.h"

void CS_PollEvents(CS_Game* game);
void CS_Update    (CS_Game* game);
void CS_Draw      (CS_Game* game);

void CS_InitGame(
        CS_Game* game,
        int width, int height,
        char* title,
        size_t draw_pool_size, size_t entity_pool_size,
        int tile_size, int target_fps,
        CS_EntityTemplate* entity_regsitry
);

void CS_SetTargetFPS(CS_Game* game, int target_fps);

#endif
