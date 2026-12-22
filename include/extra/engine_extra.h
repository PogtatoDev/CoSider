#include <SDL2/SDL.h>

#include "../drawitem.h"
#include "../windowctx.h"
#include "../room.h"

void CS_finalize_drawing(CS_DrawItem* draw_item, CS_WindowContext* window_ctx);

void CS_init_draw_ctx(CS_DrawContext* ctx, int pool_size);
void CS_init_window_ctx(
        CS_WindowContext* ctx,
        int width,
        int height,
        int target_fps,
        char* title
);

void CS_init_room_ctx(CS_RoomContext* ctx, int w, int h, int tile_size);
