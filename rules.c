#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "rules.h"

#define min(a, b) ((a) < (b) ? (a) : (b))

Move moves[256];
Move *ptr = moves;

int num_squares_to_edge[64][8];

void precompute_move_data() {
    for (int rank = 0; rank < 8; rank++) {
        for (int file = 0; file < 8; file++) {
            int n = 7 - rank;
            int s = rank;
            int e = 7 - file;
            int w = file;

            int sq = rank * 8 + file;
            num_squares_to_edge[sq][0] = n;
            num_squares_to_edge[sq][1] = s;
            num_squares_to_edge[sq][2] = e;
            num_squares_to_edge[sq][3] = w;
            num_squares_to_edge[sq][4] = min(n, e);
            num_squares_to_edge[sq][5] = min(n, w);
            num_squares_to_edge[sq][6] = min(s, e);
            num_squares_to_edge[sq][7] = min(s, w);
        }
    }
}

void generate_moves_raw(Board *board) {
    for (int sq = 0; sq < 64; sq++) {
        Piece piece = board->squares[sq];
        if (piece.piece != EMPTY && piece.color == board->side_to_move) {
            if (piece.piece == QUEEN || piece.piece == BISHOP || piece.piece == ROOK) {
                generate_sliding_moves(board, sq, piece);
            }
            if (piece.piece == KNIGHT) {
                generate_knight_moves(board, sq);
            }
            if (piece.piece == PAWN) {  
                generate_pawn_moves(board, sq);
            }
            if (piece.piece == KING) {
                generate_king_moves(board, sq);
            }
        }
    }
}

void generate_moves(Board *board) {
    generate_moves_raw(board);
    filter_illegal_moves(board);
}

void generate_knight_moves(Board *board, int sq) {
    int offsets[] = {17, 15, 10, 6, -17, -15, -10, -6};

    for (int i = 0; i < 8; i++) {
        int target_sq = sq + offsets[i];

        if (target_sq < 0 || target_sq > 63) continue;

        // check wrapping
        int file_diff = abs((target_sq % 8) - (sq % 8));
        if ((file_diff != 1) && (file_diff != 2)) continue;

        if (board->squares[target_sq].color == board->squares[sq].color) continue;

        *ptr++ = (Move){sq, target_sq};
    }
}

void generate_sliding_moves(Board *board, int sq, Piece piece) {

    int direction_offsets[] = {8, -8, 1, -1, 9, 7, -7, -9};

    int start_index = piece.piece == BISHOP ? 4 : 0;
    int end_index = piece.piece == ROOK ? 4 : 8;

    for (int dir_idx = start_index; dir_idx < end_index; dir_idx++) {
        for (int i = 0; i < num_squares_to_edge[sq][dir_idx]; i++) {
            int target_sq = sq + direction_offsets[dir_idx] * (i + 1);
            Piece piece_on_target_sq = board->squares[target_sq];

            if (piece_on_target_sq.color == piece.color) break;

            *ptr++ = (Move){sq, target_sq};

            if (piece_on_target_sq.piece != EMPTY) break;

        }
    }
}

void generate_pawn_moves(Board *board, int sq) {
    int dir = board->squares[sq].color == C_WHITE ? 1 : -1;
    int start_rank = board->squares[sq].color == C_WHITE ? 1 : 6;
    int rank = sq / 8;
    int file = sq % 8;

    // single push check
    int single = sq + dir * 8;
    if (single >= 0 && single < 64 && board->squares[single].piece == EMPTY) {
        *ptr++ = (Move){sq, single};

        // check for double push
        int double_push = sq + dir * 16;
        if (rank == start_rank && board->squares[double_push].piece == EMPTY) {
            *ptr++ = (Move){sq, double_push};
        }
    }

    // diagonal captures
    int offsets[] = {dir * 8 - 1, dir * 8 + 1};
    for (int i = 0; i < 2; i++) {
        int target_sq = sq + offsets[i];

        if (target_sq < 0 || target_sq > 63) continue;

        // check wrapping
        int file_diff = abs((target_sq % 8) - file);
        if (file_diff != 1) continue;

        Piece target_piece = board->squares[target_sq];

        if (target_piece.piece != EMPTY && target_piece.color != board->squares[sq].color) {
            *ptr++ = (Move){sq, target_sq};
        }

        // en passant
        if (target_sq == board->en_passant_sq) {
            *ptr++ = (Move){sq, target_sq};
        }
    }
}

void generate_king_moves(Board *board, int sq) {
    int offsets[] = {8, -8, 1, -1, 9, 7, -7, -9};

    for (int i = 0; i < 8; i++) {
        int target_sq = sq + offsets[i];

        if (target_sq < 0 || target_sq > 63) continue;

        // check wrapping
        int file_diff = abs((target_sq % 8) - (sq % 8));
        if (file_diff > 1) continue;

        if (board->squares[target_sq].color == board->squares[sq].color) continue;

        *ptr++ = (Move){sq, target_sq};
    }
}

void filter_illegal_moves(Board *board) {
    int color = board->side_to_move;
    int num = ptr - moves;
    Move legal[256];
    int count = 0;

    for (int i = 0; i < num; i++) {
        Board copy = *board;
        copy.squares[moves[i].to_sq] = copy.squares[moves[i].from_sq];
        copy.squares[moves[i].from_sq] = (Piece){EMPTY, NONE};

        if (!is_in_check(&copy, color)) {
            legal[count++] = moves[i];
        }
    }

    memcpy(moves, legal, count * sizeof(Move));
    ptr = moves + count;
}

int find_king(Board *board, int color) {
    for (int i = 0; i < 64; i++) {
        if (board->squares[i].piece == KING && board->squares[i].color == color) return i;
    }
    return -1;
}

bool sq_is_attacked(Board *board, int sq, int by_color) {
    Move saved[256];
    int count = ptr - moves;
    memcpy(saved, moves, count * sizeof(Move));
    Move *saved_ptr = ptr;

    Board copy = *board;
    copy.side_to_move = by_color;
    ptr = moves;
    generate_moves_raw(&copy);

    bool attacked = false;
    int num = ptr - moves;
    for (int i = 0; i < num; i++) {
        if (moves[i].to_sq == sq) {
            attacked = true;
            break;
        }
    }

    memcpy(moves, saved, count * sizeof(Move));
    ptr = saved_ptr;

    return attacked;
}

bool is_in_check(Board *board, int color) {
    int king_sq = find_king(board, color);
    int enemy = color == C_WHITE ? C_BLACK : C_WHITE;
    return sq_is_attacked(board, king_sq, enemy);
}

bool is_checkmate(Board *board) {
    ptr = moves;
    generate_moves(board);
    int num = ptr - moves;
    return num == 0 && is_in_check(board, board->side_to_move);
}

bool is_stalemate(Board *board) {
    ptr = moves;
    generate_moves(board);
    int num = ptr - moves;
    return num == 0 && !is_in_check(board, board->side_to_move);
}