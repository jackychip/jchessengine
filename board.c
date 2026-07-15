#include <stdio.h>
#include "raylib.h"
#include "board.h"

void init_board(Board *board) {

    board->squares[0] = (Piece){ROOK, WHITE, "assets/white_rook.png"};
    board->squares[1] = (Piece){KNIGHT, WHITE, "assets/white_knight.png"};
    board->squares[2] = (Piece){BISHOP, WHITE, "assets/white_bishop.png"};
    board->squares[3] = (Piece){QUEEN, WHITE, "assets/white_queen.png"};
    board->squares[4] = (Piece){KING, WHITE, "assets/white_king.png"};
    board->squares[5] = (Piece){BISHOP, WHITE, "assets/white_bishop.png"};
    board->squares[6] = (Piece){KNIGHT, WHITE, "assets/white_knight.png"};
    board->squares[7] = (Piece){ROOK, WHITE, "assets/white_rook.png"};

    for (int i = 8; i <= 15; i++) {
        board->squares[i] = (Piece){PAWN, WHITE, "assets/white_pawn.png"};
    }

    for (int i = 16; i < 47; i++) {
        board->squares[i] = (Piece){EMPTY, NONE, NULL};
    }

    for (int i = 48; i <= 55; i++) {
        board->squares[i] = (Piece){PAWN, BLACK, "assets/black_pawn.png"};
    }

    board->squares[56] = (Piece){ROOK, BLACK, "assets/black_rook.png"};
    board->squares[57] = (Piece){KNIGHT, BLACK, "assets/black_knight.png"};
    board->squares[58] = (Piece){BISHOP, BLACK, "assets/black_bishop.png"};
    board->squares[59] = (Piece){QUEEN, BLACK, "assets/black_queen.png"};
    board->squares[60] = (Piece){KING, BLACK, "assets/black_king.png"};
    board->squares[61] = (Piece){BISHOP, BLACK, "assets/black_bishop.png"};
    board->squares[62] = (Piece){KNIGHT, BLACK, "assets/black_knight.png"};
    board->squares[63] = (Piece){ROOK, BLACK, "assets/black_rook.png"};

}

void display_board(Board *board) {
    
    

}