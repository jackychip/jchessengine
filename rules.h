#ifndef RULES_H
#define RULES_H

#include "board.h"

typedef struct {
    int from_sq;
    int to_sq;
} Move;

Move moves[256]; // max legal moves in any position is 218, round to nearest power of two

void generate_moves(Board *board);
void generate_sliding_moves(Board *board, int sq, Piece piece);
bool is_legal(Board *board, Move move);
bool is_check(Board *board);
bool is_checkmate(Board *board);

#endif