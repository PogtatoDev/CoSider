#ifndef __CS_ENTITY__
#define __CS_ENTITY__

#include <SDL2/SDL.h>

#define CS_ENTITY_COLLIDING (1 << 1)
#define CS_ENTITY_NOCLIP    (1 << 2)
#define CS_ENTITY_ACTIVE    (1 << 3)

#define CS_ENTITY_UPDATE_ARGS CS_EntityBase* base, CS_Game* game, float dt
#define CS_ENTITY_READY_ARGS  CS_EntityBase* base, CS_Game* game

#include "drawitem.h"

typedef struct CS_Game CS_Game;
typedef int CS_EntityID;

typedef struct CS_EntityBase {
    SDL_FPoint position;
    SDL_FPoint sizeNOTINBYTES;

    CS_Flags      flags;
    CS_DrawItemID draw_item_id;
    CS_EntityID   id;

    void (*ready) (struct CS_EntityBase*, CS_Game*);
    void (*update)(struct CS_EntityBase*, CS_Game*, float);

    void* owner;
} CS_EntityBase;

typedef struct {
    CS_EntityBase* entity_pool;
    size_t         entity_pool_size;
    int            active_entities;
} CS_EntityContext;

CS_EntityBase* CS_EntityGetFromID(CS_EntityContext* ctx, CS_EntityID id);

CS_EntityID CS_EntityCreate(
        CS_Game* game,
        CS_EntityContext* entity_ctx,
        CS_DrawContext* draw_ctx,
        SDL_Texture* sprite,
        SDL_FPoint position,
        SDL_FPoint* size,

        CS_Flags draw_item_flags,
        CS_Flags entity_flags,
        int z_idx,

        void (*ready) (struct CS_EntityBase*, CS_Game*),
        void (*update)(struct CS_EntityBase*, CS_Game*, float),

        void* owner
);

void CS_EntityRemove(CS_DrawContext* ctx, CS_DrawItemID);

#endif
