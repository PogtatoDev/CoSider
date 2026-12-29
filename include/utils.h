#ifndef __CS_UTILS__
#define __CS_UTILS__

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include <stdlib.h>
#include <stdio.h>

#include "windowctx.h"

typedef uint32_t CS_Flags;
typedef int8_t   CS_Bool;

#define CS_True  1
#define CS_False 0

#define CS_FLAGS_NONE 0

void* CS_Alloc(size_t bytes);
void  CS_Free(void* p);

SDL_Texture* CS_LoadSprite(const char* filename, CS_WindowContext* ctx);
void CS_FreeSprite(SDL_Texture* sprite);

FILE* CS_OpenFile(const char* filename, const char* modes);
void CS_CloseFile(FILE* f);

CS_Bool CS_IsKeyDown   (uint8_t* keys_now, SDL_Scancode key);
CS_Bool CS_IsKeyPressed(uint8_t* keys_now, uint8_t* keys_notnow, SDL_Scancode key);

CS_Bool CS_IsMouseButtonDown(int mouse_state, int button_mask);

SDL_Point  CS_FPointToPoint(SDL_FPoint p);
SDL_FPoint CS_PointToFPoint(SDL_Point  p);

SDL_Rect  CS_FRectToRect(SDL_FRect r);
SDL_FRect CS_RectToFRect(SDL_Rect  r);

#endif
