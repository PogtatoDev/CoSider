#ifndef __CS_DRAWITEM__
#define __CS_DRAWITEM__

#include <SDL2/SDL.h>

#define CS_DRAWITEM_ACTIVE        (1 << 1)
#define CS_DRAWITEM_ALWAYS_ON_TOP (1 << 2)
#define CS_DRAWITEM_HAS_SRC_RECT  (1 << 3)
#define CS_DRAWITEM_HAS_ROTATION  (1 << 4)

#define CS_DRAWITEM_TYPE_RECT   1
#define CS_DRAWITEM_TYPE_SPRITE 0

#include "utils.h"

typedef int CS_DrawItemID;
typedef uint32_t CS_Flags;

typedef struct {
    SDL_FRect rect;
    SDL_Rect src_rect;

    union {
        SDL_Color rect_color;
        SDL_Texture* sprite;
    };

    CS_Flags flags;

    int type;
    int z_idx;
    int angle_deg;

    CS_DrawItemID id;
} CS_DrawItem;

typedef struct {
    CS_DrawItem*  draw_pool;
    CS_DrawItem** sorted_pool;
    int draw_pool_size;
    int active_draw_items;
} CS_DrawContext;

#endif
