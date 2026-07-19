#ifndef BOARD_H
#define BOARD_H

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE, C_WHITE, C_BLACK } ColorType;

typedef struct {
    PieceType piece;
    ColorType color;
} Piece;

typedef struct {
    Piece squares[64];
    ColorType side_to_move;
} Board;

void init_board(Board *board);

#endif