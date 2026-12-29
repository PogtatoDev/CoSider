#ifndef __CS_ENTITY__
#define __CS_ENTITY__

#include <SDL2/SDL.h>

#define CS_ENTITY_ACTIVE        (1 << 1)
#define CS_ENTITY_HAS_COLLISION (1 << 2)

#define CS_ENTITY_UPDATE_ARGS CS_Entity* base, CS_Game* game, float dt
#define CS_ENTITY_READY_ARGS  CS_Entity* base, CS_Game* game

#include "drawitem.h"

typedef struct CS_Game CS_Game;
typedef struct CS_Entity CS_Entity;
typedef int CS_EntityID;

typedef void (*CS_ReadyFn) (CS_Entity*, CS_Game*);
typedef void (*CS_UpdateFn)(CS_Entity*, CS_Game*, float);

typedef struct CS_Entity {
    SDL_FRect dest_rect;
    SDL_FRect hitbox;

    CS_Flags      flags;
    CS_DrawItemID draw_item_id;
    CS_EntityID   id;

    CS_ReadyFn  ready_func;
    CS_UpdateFn update_func;

    void* owner;
} CS_Entity;

typedef struct {
    CS_Entity*  entity_pool;
    CS_Entity** sorted_pool;
    size_t      entity_pool_size;
    int         active_entities;
} CS_EntityContext;

typedef struct {
    CS_ReadyFn   ready_func;
    CS_UpdateFn  update_func;

    SDL_Texture* sprite;

    CS_Flags entity_flags;
    CS_Flags draw_item_flags;

    int z_idx;
    void* owner;
} CS_EntityTemplate;

CS_Entity* CS_EntityGetFromID(CS_EntityContext* ctx, CS_EntityID id);

CS_EntityID CS_EntityCreate(
        CS_Game*          game,
        CS_EntityContext* entity_ctx,
        CS_DrawContext*   draw_ctx,

        SDL_FRect* dest_rect,
        CS_EntityTemplate* template
);

void CS_EntityRemove   (CS_EntityContext* ctx, CS_DrawContext* draw_ctx, CS_EntityID entity);
void CS_EntityRemovePtr(CS_EntityContext* ctx, CS_DrawContext* draw_ctx, CS_Entity*  entity);

#endif
