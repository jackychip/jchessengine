#ifndef RULES_H
#define RULES_H

#include <stdbool.h>
#include "board.h"

typedef struct {
    int from_sq;
    int to_sq;
    PieceType promotion;
} Move;

typedef struct {
    Move moves[256];
    int count;
} MoveList;

GameState get_game_state(Board *board);
void apply_move(Board *board, Move move);
void precompute_move_data();
void generate_moves_raw(Board *board, MoveList *list, bool attacks_only);
void generate_moves(Board *board, MoveList *list);
void generate_sliding_moves(Board *board, MoveList *list, int sq, Piece piece);
void generate_knight_moves(Board *board, MoveList *list, int sq);
void generate_pawn_moves(Board *board, MoveList *list, int sq, bool attacks_only);
void generate_king_moves(Board *board, MoveList *list, int sq);
void generate_castling_moves(Board *board, MoveList *list);
void filter_illegal_moves(Board *board, MoveList *list);
int find_king(Board *board, int color);
bool sq_is_attacked(Board *board, int sq, int by_color);
bool is_in_check(Board *board, int color);

long perft(Board *board, int depth);
void perft_divide(Board *board, int depth);

#endif