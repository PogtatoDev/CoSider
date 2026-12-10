#include "utils.h"
#define WINDOW_W 640
#define WINDOW_H 480

#include <engine.h>

typedef struct {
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

    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_K)) base->dest_rect.y -= speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_J)) base->dest_rect.y += speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_H)) base->dest_rect.x -= speed * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_L)) base->dest_rect.x += speed * dt;
}


void game_ready(CS_Game* game) {
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider test i guess", 256, 64, 20, 0);
    CS_SetTargetFPS(game, 144);

    SDL_Texture* tileset = CS_LoadSprite("./assets/tileset/tileset.png", &(game->window_ctx));
    CS_TileMap* tilemap = CS_CreateTileMap("assets/tilemap/hi.map", &(game->tilemap_cfg));

    CS_DrawPoolLoadTilemap(tilemap, tileset, &(game->draw_ctx));

    SDL_Texture* test = CS_LoadSprite("assets/sprite/hi.png", &(game->window_ctx));
    Player* player = CS_Alloc(sizeof(Player));
    CS_EntityID player_id = CS_EntityCreate(
            game,
            &(game->entity_ctx),
            &(game->draw_ctx),
            test,
            &(SDL_FRect) { .h = 64, .w = 64, .x = 50, .y = 50 },
            0, 0, 2,
            player_ready, player_update,
            player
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
