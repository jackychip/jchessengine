#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE, C_WHITE, C_BLACK } ColorType;

typedef struct {
    PieceType piece;
    ColorType color;
} Piece;

typedef struct {
    Piece squares[64];
    ColorType side_to_move;
    bool w_castle_king;
    bool w_castle_queen;
    bool b_castle_king;
    bool b_castle_queen;
    int en_passant_sq;
    int num_halfmoves;
    int num_fullmoves;
} Board;

void init_board(Board *board);
void load_position_from_fen(Board *board, char fen[128]);
int get_piece_from_char(char c);

#endif