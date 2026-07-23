#include <stdbool.h>
#include "board.h"
#include "rules.h"

Move moves[256];

int direction_offsets[] = {8, -8, 1, -1, 7, -7, 9, -9};

void generate_moves(Board *board) {
    for (int sq = 0; sq < 64; sq++) {
        Piece piece = board->squares[sq];
        if (piece.color == board->side_to_move) {
            if (piece.piece == QUEEN || piece.piece == BISHOP || piece.piece == ROOK) {
                generate_sliding_moves(board, sq, piece);
            }
        }
    }
}

void generate_sliding_moves(Board *board, int sq, Piece piece) {

    int start_index = piece.piece == BISHOP ? 4 : 0;
    int end_index = piece.piece == ROOK ? 4 : 8;

    for (int dir_idx = start_index; dir_idx < end_index; dir_idx++) {

    }

}