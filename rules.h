#ifndef RULES_H
#define RULES_H

#include "board.h"

typedef struct {
    int from_sq;
    int to_sq;
} Move;

extern Move moves[256]; // max legal moves in any position is 218, round to nearest power of two
extern Move *ptr;

void precompute_move_data();
void generate_moves_raw(Board *board);
void generate_moves(Board *board);
void generate_sliding_moves(Board *board, int sq, Piece piece);
void generate_knight_moves(Board *board, int sq);
void generate_pawn_moves(Board *board, int sq);
void generate_king_moves(Board *board, int sq);
void filter_illegal_moves(Board *board);
int find_king(Board *board, int color);
bool sq_is_attacked(Board *board, int sq, int by_color);
bool is_legal(Board *board, Move move);
bool is_in_check(Board *board, int color);
bool is_checkmate(Board *board);
bool is_stalemate(Board *board);

#endif