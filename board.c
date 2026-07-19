#include <stdio.h>
#include "raylib.h"
#include "board.h"

void init_board(Board *board) {

    board->squares[0] = (Piece){ROOK, C_WHITE};
    board->squares[1] = (Piece){KNIGHT, C_WHITE};
    board->squares[2] = (Piece){BISHOP, C_WHITE};
    board->squares[3] = (Piece){QUEEN, C_WHITE};
    board->squares[4] = (Piece){KING, C_WHITE,};
    board->squares[5] = (Piece){BISHOP, C_WHITE};
    board->squares[6] = (Piece){KNIGHT, C_WHITE};
    board->squares[7] = (Piece){ROOK, C_WHITE};

    for (int i = 8; i <= 15; i++) {
        board->squares[i] = (Piece){PAWN, C_WHITE};
    }

    for (int i = 16; i < 47; i++) {
        board->squares[i] = (Piece){EMPTY, NONE};
    }

    for (int i = 48; i <= 55; i++) {
        board->squares[i] = (Piece){PAWN, C_BLACK};
    }

    board->squares[56] = (Piece){ROOK, C_BLACK};
    board->squares[57] = (Piece){KNIGHT, C_BLACK};
    board->squares[58] = (Piece){BISHOP, C_BLACK};
    board->squares[59] = (Piece){QUEEN, C_BLACK};
    board->squares[60] = (Piece){KING, C_BLACK};
    board->squares[61] = (Piece){BISHOP, C_BLACK};
    board->squares[62] = (Piece){KNIGHT, C_BLACK};
    board->squares[63] = (Piece){ROOK, C_BLACK};

}