#include <stdlib.h>
#include <string.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <utils.h>
#include <drawpool.h>
#include <windowctx.h>

void* CS_Alloc(size_t bytes) {
    void* p = malloc(bytes);
    if (p == NULL) exit(1);

    memset(p, 0, bytes);
    return p;
}

void CS_Free(void* p) {
    if (p) free(p);
}

SDL_Texture* CS_LoadSprite(const char* filename, CS_WindowContext* ctx) {
    SDL_Texture* sprite = IMG_LoadTexture(ctx->renderer, filename);
    if (sprite == NULL) {
        printf("hi it doesnt exist\n");
        printf("%s\n", IMG_GetError());
        exit(2);
    }

    return sprite;
}

void CS_FreeSprite(SDL_Texture* sprite) {
    if (sprite) SDL_DestroyTexture(sprite);
}

FILE* CS_OpenFile(const char* filename, const char* modes) {
    FILE* f = fopen(filename, modes);
    if (f == NULL) {
        perror("hi it doesnt exist (fopen edition)");
        exit(3);
    }

    return f;
}

void CS_CloseFile(FILE* f) {
    if (f) fclose(f);
}

CS_Bool CS_IsKeyDown(uint8_t* keys_now, SDL_Scancode key) {
    if (keys_now[key]) {
        return 1;
    }

    return 0;
}

CS_Bool CS_IsKeyPressed(uint8_t* keys_now, uint8_t* keys_notnow, SDL_Scancode key) {
    if (keys_now[key] && !keys_notnow[key]) {
        return 1;
    }

    return 0;
}

CS_Bool CS_IsMouseButtonDown(int mouse_state, int button_mask) {
    return mouse_state & button_mask;
}

SDL_Point CS_FPointToPoint(SDL_FPoint p) {
    return (SDL_Point) {
        .x = p.x,
        .y = p.y
    };
}

SDL_FPoint CS_PointToFPoint(SDL_Point p) {
    return (SDL_FPoint) {
        .x = p.x,
        .y = p.y
    };
}

SDL_Rect CS_FRectToRect(SDL_FRect r) {
    return (SDL_Rect) {
        .x = r.x,
        .y = r.y,
        .w = r.w,
        .h = r.h
    };
}

SDL_FRect CS_RectToFRect(SDL_Rect r) {
    return (SDL_FRect) {
        .x = r.x,
        .y = r.y,
        .w = r.w,
        .h = r.h
    };
}
