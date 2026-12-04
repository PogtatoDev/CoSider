#ifndef __CS_DRAWPOOL__
#define __CS_DRAWPOOL__

#include <SDL2/SDL.h>

#include "utils.h"
#include "drawitem.h"

int CS_DrawPoolInsertSprite(
        CS_DrawContext* ctx,
        SDL_Texture* sprite,
        SDL_FPoint position,
        SDL_FPoint* size,
        int z_idx,
        CS_Flags flags
);

int CS_DrawPoolInsertRect(
        CS_DrawContext* ctx,
        SDL_FRect* rect,
        SDL_Color color,
        int z_idx,
        CS_Flags flags
);

CS_DrawItem* CS_DrawPoolGetItemFromID(CS_DrawContext* ctx, CS_DrawItemID id);
void         CS_DrawPoolRemove       (CS_DrawContext* ctx, CS_DrawItemID id);
void         CS_DrawPoolClear        (CS_DrawContext* ctx);

#endif
