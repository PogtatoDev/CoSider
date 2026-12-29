#include <SDL2/SDL.h>
#include <stdio.h>

#include <drawitem.h>
#include <drawpool.h>

int CS_cmp_z_idx(const void* a, const void* b) {
    const CS_DrawItem* item1 = (CS_DrawItem*)a;
    const CS_DrawItem* item2 = (CS_DrawItem*)b;

    if (!(item1->flags & CS_DRAWITEM_ACTIVE) && !(item2->flags & CS_DRAWITEM_ACTIVE)) return 0;
    if (!(item1->flags & CS_DRAWITEM_ACTIVE)) return 1;
    if (!(item2->flags & CS_DRAWITEM_ACTIVE)) return -1;

    return (item1->z_idx - item2->z_idx);
}

static inline int CS_find_empty_slot(CS_DrawContext* ctx) {
    int idx = -1;
    for (int i = ctx->active_draw_items; i < ctx->draw_pool_size; i++) {
        if (!(ctx->draw_pool[i].flags & CS_DRAWITEM_ACTIVE)) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        fputs(".PlayBoi Carti! c version)", stderr);
        exit(-1);
    }

    return idx;
}

CS_DrawItemID CS_draw_pool_finalize_insertion(
        CS_DrawContext* ctx,
        int z_idx,
        int idx,
        CS_Flags flags
) {
    if (z_idx == -1) {
        ctx->draw_pool[idx].z_idx = idx;
    } else {
        ctx->draw_pool[idx].z_idx = z_idx;
    }

    ctx->draw_pool[idx].flags |= CS_DRAWITEM_ACTIVE;
    ctx->draw_pool[idx].flags |= flags;
    ctx->active_draw_items += 1;
    CS_DrawItemID id = ctx->draw_pool[idx].id;

    qsort(ctx->sorted_pool, ctx->draw_pool_size, sizeof(CS_DrawItem*), CS_cmp_z_idx);

    return id;
}

CS_DrawItemID CS_DrawPoolInsertSprite(
        CS_DrawContext* ctx,
        SDL_Texture* sprite,
        SDL_Rect* src_rect,
        SDL_FRect* dest_rect,
        int z_idx,
        CS_Flags flags
) {
    int idx = CS_find_empty_slot(ctx);

    // seeyuhis

    if (dest_rect) {
        ctx->draw_pool[idx].rect = *dest_rect;

        if (dest_rect->w == -1 || dest_rect->h == -1) {
            int w, h;

            SDL_QueryTexture(
                    sprite,
                    NULL, NULL,
                    &w, &h
            );

            ctx->draw_pool[idx].rect.w = w;
            ctx->draw_pool[idx].rect.h = h;
        }
    }

    if (src_rect) {
        ctx->draw_pool[idx].src_rect = *src_rect;
        ctx->draw_pool[idx].flags |= CS_DRAWITEM_HAS_SRC_RECT;
    }

    ctx->draw_pool[idx].type     = CS_DRAWITEM_TYPE_SPRITE;
    ctx->draw_pool[idx].sprite   = sprite;

    return CS_draw_pool_finalize_insertion(ctx, z_idx, idx, flags);
}

CS_DrawItemID CS_DrawPoolInsertRect(
        CS_DrawContext* ctx,
        SDL_FRect* rect,
        SDL_Color color,
        int z_idx,
        CS_Flags flags
) {
    int idx = CS_find_empty_slot(ctx);

    ctx->draw_pool[idx].type       = CS_DRAWITEM_TYPE_RECT;
    ctx->draw_pool[idx].rect       = *rect;
    ctx->draw_pool[idx].rect_color = color;

    return CS_draw_pool_finalize_insertion(ctx, z_idx, idx, flags);
}

CS_DrawItem* CS_DrawPoolGetItemFromID(CS_DrawContext* ctx, int id) {
    for (int i = 0; i < ctx->draw_pool_size; i++) {
        if (ctx->draw_pool[i].id == id) {
            return &ctx->draw_pool[i];
        }
    }

    return NULL;
}



CS_Bool CS_DrawPoolRemove(
        CS_DrawContext* ctx,
        int draw_item_id
) {
    for (int i = 0; i < ctx->draw_pool_size; i++) {
        if (ctx->draw_pool[i].id == draw_item_id && (ctx->draw_pool[i].flags & CS_DRAWITEM_ACTIVE)) {
            ctx->draw_pool[i].flags &= ~CS_DRAWITEM_ACTIVE;
            ctx->active_draw_items -= 1;

            qsort(ctx->sorted_pool, ctx->draw_pool_size, sizeof(CS_DrawItem*), CS_cmp_z_idx);

            return CS_True;
        }
    }

    return CS_False;
}

void CS_DrawPoolClear(CS_DrawContext* ctx) {
    for (int i = 0; i < ctx->draw_pool_size; i++) {
        ctx->draw_pool[i].flags &= ~CS_DRAWITEM_ACTIVE;
    }

    ctx->active_draw_items = 0;
}
