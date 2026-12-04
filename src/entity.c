#include <SDL2/SDL.h>

#define CS_ENTITY_COLLIDING (1 << 1)
#define CS_ENTITY_NOCLIP    (1 << 2)
#define CS_ENTITY_ACTIVE    (1 << 3)

#define CS_ENTITY_UPDATE_ARGS CS_EntityBase* base, CS_Game* game, float dt
#define CS_ENTITY_READY_ARGS  CS_EntityBase* base, CS_Game* game

#include <entity.h>
#include <drawpool.h>

typedef struct CS_Game CS_Game;
typedef int CS_EntityID;

int CS_push_inactive(const void* a, const void* b) {
    const CS_EntityBase* item1 = (CS_EntityBase*)a;
    const CS_EntityBase* item2 = (CS_EntityBase*)b;

    if (!(item1->flags & CS_ENTITY_ACTIVE) && !(item2->flags & CS_ENTITY_ACTIVE)) return 0;
    if (!(item1->flags & CS_ENTITY_ACTIVE)) return 1;
    if (!(item2->flags & CS_ENTITY_ACTIVE)) return -1;

    return (item1->id - item2->id);
}

CS_EntityBase* CS_EntityGetFromID(CS_EntityContext* ctx, int id) {
    for (int i = 0; i < ctx->active_entities; i++) {
        if (ctx->entity_pool[i].id == id) {
            return &(ctx->entity_pool[i]);
        }
    }

    return NULL;
}

CS_EntityID CS_entity_finalize_creation(
        CS_EntityBase* entity,
        SDL_FPoint position,
        SDL_FPoint size,
        CS_DrawItemID draw_item_id,
        CS_Flags flags,
        void (*ready) (struct CS_EntityBase*, CS_Game* game),
        void (*update)(struct CS_EntityBase*, CS_Game*, float),
        void* owner,
        CS_EntityContext* ctx,
        CS_Game* game
) {
    entity->position = position;
    entity->sizeNOTINBYTES = size;
    entity->flags |= (CS_ENTITY_ACTIVE | flags);
    entity->draw_item_id = draw_item_id;
    entity->update = update;
    if (owner) {
        entity->owner = owner;
    }

    ctx->active_entities += 1;
    entity->ready = ready;

    if (entity->ready) {
        entity->ready(entity, game);
    }

    int id = entity->id;
    qsort(ctx->entity_pool, ctx->entity_pool_size, sizeof(CS_EntityBase), CS_push_inactive);
    return id;
}

CS_EntityID CS_EntityCreate(
        CS_Game* game,

        CS_EntityContext* entity_ctx,
        CS_DrawContext*   draw_ctx,

        SDL_Texture* sprite,

        SDL_FPoint position,
        SDL_FPoint* size,

        CS_Flags draw_item_flags,
        CS_Flags entity_flags,

        int z_idx,

        void (*ready) (struct CS_EntityBase*, CS_Game*),
        void (*update)(struct CS_EntityBase*, CS_Game*, float),

        void* owner
) {
    int idx = -1;
    for (int i = 0; i < entity_ctx->entity_pool_size; i++) {
        if (!(entity_ctx->entity_pool[i].flags & CS_ENTITY_ACTIVE)) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("br.c");
        exit(1);
    }


    int draw_item_id = CS_DrawPoolInsertSprite(
            draw_ctx,
            sprite,
            position,
            size,
            z_idx,
            draw_item_flags
    );

    SDL_FRect* rect = &CS_DrawPoolGetItemFromID(draw_ctx, draw_item_id)->rect;
    return CS_entity_finalize_creation(
            &(entity_ctx->entity_pool[idx]),
            position, (SDL_FPoint) { rect->w, rect->h },
            draw_item_id, entity_flags,
            ready, update, owner,
            entity_ctx, game
    );
}
