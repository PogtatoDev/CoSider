#ifndef __CS_ANIMATION__
#define __CS_ANIMATION__

#include <SDL2/SDL.h>

typedef struct {
    SDL_Texture** frames;
    int default_frame_length;
    int current_frame_length;
} CS_Animation;

#endif
