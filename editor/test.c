#include "utils.h"
#include <engine.h>

void ready(CS_ENTITY_READY_ARGS)
{
    printf("hi!\n");
}

CS_EntityTemplate entity_registry[] = {
    [1] = {
        .ready_func = ready
    }
};

void init_registry(CS_Game* game)
{
    game->entity_registry[1].sprite = CS_LoadSprite("../example/assets/sprite/hi.png", &(game->window_ctx));
}

int main(void)
{
    CS_Game* game = CS_Alloc(sizeof(CS_Game));
    CS_InitGame(
            game,
            640, 480,
            "CoSider!",
            1024, 256, 20, 144,
            entity_registry
    );

    init_registry(game);
    SDL_RenderSetScale(game->window_ctx.renderer, 0.1f, 0.1f);

    CS_Room* room = CS_CreateRoom(
            &game->room_ctx,
            &game->window_ctx,
            "testing/test_room.room"
    );

    CS_ChangeRoom(&game->room_ctx, room);

    while (game->is_open) {
        CS_Update(game);
        CS_Draw(game);
    }

    return 0;
}
