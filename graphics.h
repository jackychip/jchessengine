#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "rules.h"
#include "board.h"
#include "raylib.h"

extern const int SCREEN_HEIGHT;
extern const int SCREEN_WIDTH;
extern const int PIECE_SIZE;

extern Texture2D piece_textures[3][7];

typedef struct {
    int dragging;
    int from_square;
    Piece held_piece;
    bool promoting;
    Move pending_move;
} InputState;

extern InputState input_state;

void init_graphics();
void draw_board(Board *board);
void handle_input(Board *board);
void deinit_graphics();

#endif