#include "drawitem.h"
#include <SDL2/SDL.h>

#include <entity.h>
#include <drawpool.h>

typedef struct CS_Game CS_Game;
typedef int CS_EntityID;

int CS_push_inactive(const void* a, const void* b) {
    const CS_Entity* item1 = (CS_Entity*)a;
    const CS_Entity* item2 = (CS_Entity*)b;

    if (!(item1->flags & CS_ENTITY_ACTIVE) && !(item2->flags & CS_ENTITY_ACTIVE)) return 0;
    if (!(item1->flags & CS_ENTITY_ACTIVE)) return 1;
    if (!(item2->flags & CS_ENTITY_ACTIVE)) return -1;

    return (item1->id - item2->id);
}

static inline int CS_find_empty_slot(CS_EntityContext* ctx) {
    int idx = -1;
    for (int i = ctx->active_entities; i < ctx->entity_pool_size; i++) {
        if (!(ctx->sorted_pool[i]->flags & CS_ENTITY_ACTIVE)) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        fputs(".cat (seey.c version)", stderr);
        exit(-1);
    }

    return idx;
}

CS_Entity* CS_EntityGetFromID(CS_EntityContext* ctx, int id) {
    for (int i = 0; i < ctx->active_entities; i++) {
        if (ctx->sorted_pool[i]->id == id) {
            return ctx->sorted_pool[i];
        }
    }

    return NULL;
}

CS_EntityID CS_entity_finalize_creation(
        CS_Entity* entity,
        SDL_FRect* dest_rect,
        CS_DrawItemID draw_item_id,
        CS_Flags flags,
        void (*ready) (struct CS_Entity*, CS_Game* game),
        void (*update)(struct CS_Entity*, CS_Game*, float),
        void* owner,
        CS_EntityContext* ctx,
        CS_Game* game
) {
    entity->dest_rect = *dest_rect;
    entity->hitbox    = *dest_rect;

    entity->flags |= (CS_ENTITY_ACTIVE | flags);
    entity->draw_item_id = draw_item_id;
    entity->update_func = update;

    if (owner) {
        entity->owner = owner;
    }

    ctx->active_entities += 1;

    entity->ready_func = ready;
    if (entity->ready_func) {
        entity->ready_func(entity, game);
    }

    int id = entity->id;
    qsort(ctx->sorted_pool, ctx->entity_pool_size, sizeof(CS_Entity*), CS_push_inactive);
    return id;
}

CS_EntityID CS_EntityCreate(
        CS_Game* game,
        CS_EntityContext* entity_ctx,
        CS_DrawContext* draw_ctx,

        SDL_FRect* dest_rect,

        CS_Flags draw_item_flags,
        int z_idx,

        CS_EntityTemplate* template,

        void* owner
) {
    int idx = CS_find_empty_slot(entity_ctx);

    CS_DrawItemID draw_item_id = CS_DrawPoolInsertSprite(
            draw_ctx,
            template->sprite,
            NULL,
            dest_rect,
            z_idx,
            draw_item_flags
    );

    SDL_FRect* rect = &CS_DrawPoolGetItemFromID(draw_ctx, draw_item_id)->rect;
    return CS_entity_finalize_creation(
            &(entity_ctx->entity_pool[idx]),
            rect,
            draw_item_id, template->flags,
            template->ready_func, template->update_func, owner,
            entity_ctx, game
    );
}

void CS_EntityRemove(
        CS_EntityContext* entity_ctx,
        CS_DrawContext*   draw_ctx,
        CS_EntityID       entity
) {
    CS_Entity* e = CS_EntityGetFromID(entity_ctx, entity);
    e->flags = 0;
    entity_ctx->active_entities -= 1;
    qsort(entity_ctx->sorted_pool, entity_ctx->entity_pool_size, sizeof(CS_Entity*), CS_push_inactive);

    CS_DrawPoolRemove(draw_ctx, e->draw_item_id);
}

void CS_EntityRemovePtr(
        CS_EntityContext* entity_ctx,
        CS_DrawContext*   draw_ctx,
        CS_Entity*        entity
) {
    entity->flags = 0;
    entity_ctx->active_entities -= 1;
    qsort(entity_ctx->sorted_pool, entity_ctx->entity_pool_size, sizeof(CS_Entity*), CS_push_inactive);

    CS_DrawPoolRemove(draw_ctx, entity->draw_item_id);
}
