#ifndef __EDITOR_STRUCTS__
#define __EDITOR_STRUCTS__

#include <engine.h>

typedef enum {
    EDITOR_MODE_TILE,
    EDITOR_MODE_COLLISION,
    EDITOR_MODE_ENTITY,
    EDITOR_MODE_DRAWITEM,
} EDITOR_MODE;

typedef struct {
    CS_DrawItemID id;
    int n;
} Tile;

typedef struct {
    Tile tile;

    char* sprite_path;
    int entity_idx;

    CS_Bool collision;
} Cell;

typedef struct {
    CS_EntityID entity_id;
    CS_EntityID tile_display;

    Cell* cells;
    FILE* output_file;

    int tileset_width;
    int current_n;

    EDITOR_MODE mode;
} CellHandler;

#endif
