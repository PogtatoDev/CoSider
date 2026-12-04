#include "room.h"
#define WINDOW_W 640
#define WINDOW_H 480

#include <engine.h>

void test_update(CS_ENTITY_UPDATE_ARGS) {
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_W)) base->position.y -= 60 * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_S)) base->position.y += 60 * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_A)) base->position.x -= 60 * dt;
    if (CS_IsKeyDown(game->keys_now, SDL_SCANCODE_D)) base->position.x += 60 * dt;
}

void test_ready(CS_ENTITY_READY_ARGS) {
    printf("hi im ready\n");
    printf("%f\n", base->sizeNOTINBYTES.x);
}

void game_ready(CS_Game* game) {
    CS_InitGame(game, WINDOW_W, WINDOW_H, "CoSider test i guess", 256, 64, 20);

    CS_TileSet* tileset = CS_CreateTileset("assets/tileset/hi2.tileset", &(game->window_ctx));
    CS_TileMap* tilemap = CS_CreateTileMap("assets/tilemap/hi.map", &(game->tilemap_cfg));

    CS_DrawPoolLoadTilemap(tilemap, tileset, &(game->draw_ctx), game->window_ctx.width);

    SDL_Texture* test = CS_LoadSprite("assets/sprite/hi.png", &(game->window_ctx));
    CS_EntityCreate(
            game,
            &(game->entity_ctx),
            &(game->draw_ctx),
            test,
            (SDL_FPoint) { 67, 67 },
            &(SDL_FPoint) { .x = 40, .y = 40 },
            0, 0, 2,
            test_ready, test_update,
            NULL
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
