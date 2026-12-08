#ifndef __WINDOWCTX__
#define __WINDOWCTX__

#include <SDL2/SDL.h>

typedef struct {
    SDL_Event event;
    SDL_DisplayMode display_mode;
    SDL_Renderer* renderer;
    SDL_Window* window;
    SDL_Point mouse_pos;

    char* base_path;

    int width;
    int height;

    int target_fps;
    float dt;
    uint64_t last_now;
} CS_WindowContext;

#endif
