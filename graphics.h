#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "board.h"
#include "raylib.h"

extern const int SCREEN_HEIGHT;
extern const int SCREEN_WIDTH;
const int PIECE_SIZE;

Texture2D piece_textures[2][7];

typedef struct {
    
} InputState;

void init_graphics();
void draw_board(Board *board);
void deinit_graphics();

#endif