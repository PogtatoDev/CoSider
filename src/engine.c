#include "extra/room_extra.h"
#include "room.h"
#include "utils.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_filesystem.h>
#include <SDL2/SDL_render.h>
#include <stdlib.h>
#include <string.h>

#include <engine.h>
#include <game.h>
#include <drawitem.h>
#include <drawpool.h>

void CS_PollEvents(CS_Game* game) {
    memcpy(game->window_ctx.keys_notnow, game->window_ctx.keys_now, SDL_NUM_SCANCODES);

    while (SDL_PollEvent(&game->window_ctx.event)) {
        if (game->window_ctx.event.type == SDL_QUIT) {
            game->is_open = 0;
        }
    }

    const uint8_t* texas = SDL_GetKeyboardState(NULL);
    memcpy(game->window_ctx.keys_now, texas, SDL_NUM_SCANCODES);

    int x, y;
    game->window_ctx.mouse_state = SDL_GetMouseState(&x, &y);
    SDL_RenderWindowToLogical(
            game->window_ctx.renderer,
            x, y,
            &(game->window_ctx.mouse_pos.x),
            &(game->window_ctx.mouse_pos.y)
    );
}

void CS_Update(CS_Game* game) {
    CS_PollEvents(game);

    uint64_t now = SDL_GetPerformanceCounter();
    game->window_ctx.dt = (float)(now - game->window_ctx.last_now) / (float)SDL_GetPerformanceFrequency();
    game->window_ctx.last_now = now;
    if (game->window_ctx.dt > 0.05f) game->window_ctx.dt = 0.05f;

    for (size_t i = 0; i < game->entity_ctx.active_entities; i++) {
        if (!(game->entity_ctx.sorted_pool[i]->flags & CS_ENTITY_ACTIVE)) continue;

        CS_Entity* current_entity = game->entity_ctx.sorted_pool[i];

        if (current_entity->flags & CS_ENTITY_HAS_COLLISION) {
            // collision check wohoho
        }

        if (current_entity->update_func) {
            current_entity->update_func(current_entity, game, game->window_ctx.dt);
        }

        CS_DrawItem* draw_item = CS_DrawPoolGetItemFromID(&(game->draw_ctx), current_entity->draw_item_id);
        if (!(draw_item->flags & CS_DRAWITEM_ACTIVE)) continue;

        draw_item->rect = current_entity->dest_rect;
    }

    if (game->room_ctx.room_change_pending) {
        CS_unload_room(
                &(game->draw_ctx),
                &(game->entity_ctx),
                &(game->room_ctx)
        );

        CS_load_room(
                game,
                &(game->room_ctx),
                &(game->draw_ctx),
                &(game->entity_ctx),
                &(game->window_ctx),
                game->entity_registry,
                game->room_ctx.next_room,
                game->room_ctx.tileset
        );

        game->room_ctx.room_change_pending = CS_False;
        game->room_ctx.next_room           = NULL;
    }

    float elapsed =
        (float)(SDL_GetPerformanceCounter() - now) /
        (float)SDL_GetPerformanceFrequency();

    if (elapsed < 1.0 / game->window_ctx.target_fps) {
        SDL_Delay((1.0 / game->window_ctx.target_fps - elapsed) * 1000);
    }
}


void CS_finalize_drawing(CS_DrawItem* draw_item, CS_WindowContext* window_ctx) {
    switch (draw_item->type) {
        case CS_DRAWITEM_TYPE_RECT: {
            SDL_Color* c = &(draw_item->rect_color);

            SDL_SetRenderDrawColor(
                    window_ctx->renderer,
                    c->r,
                    c->g,
                    c->b,
                    c->a
            );

            SDL_RenderFillRectF(window_ctx->renderer, &(draw_item->rect));
            break;
        }

        case CS_DRAWITEM_TYPE_SPRITE: {
            SDL_Rect* src_rect;
            if (draw_item->flags & CS_DRAWITEM_HAS_SRC_RECT) src_rect = &draw_item->src_rect;
            else                                             src_rect = NULL;

            SDL_RenderCopyF(
                    window_ctx->renderer,
                    draw_item->sprite,
                    src_rect,
                    &(draw_item->rect)
            );
            break;
         }
    }
}

void CS_Draw(CS_Game* game) {
    // seeyuh;
    SDL_SetRenderDrawColor(game->window_ctx.renderer, 0, 0, 0, 255);
    SDL_RenderClear(game->window_ctx.renderer);

    CS_DrawItem** always_on_top_buffer = CS_Alloc(game->draw_ctx.draw_pool_size * sizeof(CS_DrawItem*));
    for (int i = 0; i < game->draw_ctx.active_draw_items; i++) {
        always_on_top_buffer[i] = NULL;
    }

    int always_on_top_buffer_idx = 0;

    for (int i = 0; i < game->draw_ctx.active_draw_items; i++) {
        if (!(game->draw_ctx.sorted_pool[i]->flags & CS_DRAWITEM_ACTIVE)) continue;
        CS_DrawItem* current_draw_item = game->draw_ctx.sorted_pool[i];

        if (current_draw_item->flags & CS_DRAWITEM_ALWAYS_ON_TOP) {
            always_on_top_buffer[always_on_top_buffer_idx] = current_draw_item;
            always_on_top_buffer_idx += 1;
            continue;
        }

        CS_finalize_drawing(current_draw_item, &(game->window_ctx));
    }

    for (int i = 0; i < game->draw_ctx.active_draw_items; i++) {
        if (always_on_top_buffer[i]) {
            CS_finalize_drawing(always_on_top_buffer[i], &(game->window_ctx));
        }
    }

    CS_Free(always_on_top_buffer);

    SDL_RenderPresent(game->window_ctx.renderer);
    // w faps!;
}

void CS_init_draw_ctx(CS_DrawContext* ctx, int pool_size) {
    ctx->draw_pool_size = pool_size;
    ctx->draw_pool   = (CS_DrawItem*) CS_Alloc(sizeof(CS_DrawItem)  * ctx->draw_pool_size);
    ctx->sorted_pool = (CS_DrawItem**)CS_Alloc(sizeof(CS_DrawItem*) * ctx->draw_pool_size);
    ctx->active_draw_items = 0;

    for (int i = 0; i < ctx->draw_pool_size; i++) {
        ctx->draw_pool[i].flags = 0;
        ctx->draw_pool[i].id = i;
        ctx->sorted_pool[i] = &ctx->draw_pool[i];
    }
}

void CS_init_entity_ctx(CS_EntityContext* ctx, size_t pool_size) {
    ctx->entity_pool_size = pool_size;
    ctx->entity_pool = (CS_Entity*) CS_Alloc(sizeof(CS_Entity)  * ctx->entity_pool_size);
    ctx->sorted_pool = (CS_Entity**)CS_Alloc(sizeof(CS_Entity*) * ctx->entity_pool_size);
    ctx->active_entities = 0;

    for (int i = 0; i < ctx->entity_pool_size; i++) {
        ctx->entity_pool[i].flags = 0;
        ctx->entity_pool[i].id = i;
        ctx->sorted_pool[i] = &ctx->entity_pool[i];
    }
}

void CS_init_window_ctx(
        CS_WindowContext* ctx,
        int width,
        int height,
        int target_fps,
        char* title
) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("shits fucked\n");
        exit(67);
    }

    IMG_Init(IMG_INIT_PNG);
    IMG_Init(IMG_INIT_JPG);

    ctx->window = SDL_CreateWindow(
            title,
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            width, height,
            SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    ctx->renderer = SDL_CreateRenderer(ctx->window, -1, SDL_RENDERER_ACCELERATED);
    ctx->height = height;
    ctx->width = width;
    ctx->last_now = SDL_GetPerformanceCounter();
    ctx->base_path = SDL_GetBasePath();

    SDL_RenderSetLogicalSize(ctx->renderer, width, height);
    SDL_RenderSetIntegerScale(ctx->renderer, SDL_TRUE);
    SDL_GetDesktopDisplayMode(-1, &ctx->display_mode);
}

void CS_init_room_ctx(CS_RoomContext* ctx, int w, int h, int tile_size) {
    ctx->tile_arr_size = (w / tile_size) * (h / tile_size);

    ctx->current_room = CS_Alloc(sizeof(CS_LoadedRoom));
    CS_LoadedRoom* r  = ctx->current_room;
    r->room_drawitems      = CS_Alloc(ctx->tile_arr_size * sizeof(CS_DrawItemID));
    r->room_tile_drawitems = CS_Alloc(ctx->tile_arr_size * sizeof(CS_DrawItemID));
    r->room_entities       = CS_Alloc(ctx->tile_arr_size * sizeof( CS_EntityID ));
    r->collisions          = CS_Alloc(ctx->tile_arr_size * sizeof(  SDL_FRect  ));

    memset(r->room_drawitems     , -1, ctx->tile_arr_size * sizeof(CS_DrawItemID));
    memset(r->room_tile_drawitems, -1, ctx->tile_arr_size * sizeof(CS_DrawItemID));
    memset(r->room_entities      , -1, ctx->tile_arr_size * sizeof( CS_EntityID ));
    memset(r->collisions         , -1, ctx->tile_arr_size * sizeof(  SDL_FRect  ));

    ctx->w = w;
    ctx->h = h;
    ctx->tile_size = tile_size;
}

void CS_InitGame(
        CS_Game* game,
        int width, int height,
        char* title,
        size_t draw_pool_size, size_t entity_pool_size,
        int tile_size, int target_fps,
        CS_EntityTemplate* entity_regsitry
) {
    CS_init_entity_ctx(&game->entity_ctx, entity_pool_size);
    CS_init_window_ctx(&game->window_ctx, width, height, target_fps, title);
    CS_init_room_ctx  (&game->room_ctx  , width, height, tile_size);
    CS_init_draw_ctx  (&game->draw_ctx  , draw_pool_size);

    game->entity_registry = entity_regsitry;
    game->is_open = CS_True;
}

void CS_SetTargetFPS(CS_Game* game, int target_fps) {
    game->window_ctx.target_fps = target_fps;
}

void CS_kill_shit(CS_Game* game) {
    CS_Free(game->draw_ctx  .  draw_pool);
    CS_Free(game->entity_ctx.entity_pool);

    CS_Free(&(game->  draw_ctx));
    CS_Free(&(game->entity_ctx));
}
