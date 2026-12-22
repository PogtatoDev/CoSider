#define WINDOW_W 640
#define WINDOW_H 480

#include <engine.h>
#include "entity_func_decl.h"

typedef enum {
    ENTITY_PLAYER,
    ENTITY_HI
} ENTITY_IDX;

CS_EntityTemplate entity_registry[] = {
    [ENTITY_PLAYER] = {
        .ready_func  = player_ready,
        .update_func = player_update,
        .flags       = CS_FLAGS_NONE,
    },

    [ENTITY_HI] = { 0 }
};

typedef struct {
    CS_EntityID id;
    CS_EntityID hi_id;

    float base_speed;
    float sprint_speed;
} Player;

void player_ready(CS_ENTITY_READY_ARGS) {
    Player* player = (Player*)base->owner;
    player->base_speed   = 50.0;
    player->sprint_speed = 120.0;

    printf("hi im ready\n");
    printf("%f\n", base->dest_rect.x);
}

void player_update(CS_ENTITY_UPDATE_ARGS) {
    Player* player = (Player*)base->owner;
    float speed;

    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_LSHIFT)) speed = player->sprint_speed;
    else speed = player->base_speed;

    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_UP   )) base->dest_rect.y -= speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_DOWN )) base->dest_rect.y += speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_LEFT )) base->dest_rect.x -= speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_RIGHT)) base->dest_rect.x += speed * dt;

    CS_Entity* hi_entity     = CS_EntityGetFromID(&(game->entity_ctx), player->hi_id);
    CS_Entity* player_entity = CS_EntityGetFromID(&(game->entity_ctx), player->id);

    if (hi_entity->hitbox.h == player_entity->hitbox.x) {
        exit(1);
    }
}

void game_ready(CS_Game* game) {
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider test i guess", 256, 64, 20, 0);
    CS_SetTargetFPS(game, 144);

    entity_registry[ENTITY_PLAYER].sprite = CS_LoadSprite("assets/sprite/hi.png", &(game->window_ctx));

    Player* player = CS_Alloc(sizeof(Player));
    CS_EntityID player_entity = CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            &(SDL_FRect) { .x = 0, .y = 0, .h = 80, .w = 40 },
            CS_FLAGS_NONE, -1, &entity_registry[ENTITY_PLAYER], player
    );

    entity_registry[ENTITY_HI].sprite = CS_LoadSprite("assets/tileset/tileset.png", &(game->window_ctx));
    CS_EntityCreate(
            game, &(game->entity_ctx), &(game->draw_ctx),
            &(SDL_FRect) { .x = 60, .y = 70, .h = -1, .w = -1},
            CS_FLAGS_NONE, -1, &entity_registry[ENTITY_HI], NULL
    );
}

int main(void) {
    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    game_ready(game);

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    free(game);

    return 0;
}
