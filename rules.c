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

void apply_move(Board *board, Move move) {
    Piece moving  = board->squares[move.from_sq];
    Piece captured = board->squares[move.to_sq];
    int dir = moving.color == C_WHITE ? 1 : -1;

    // en passant capture
    if (moving.piece == PAWN && move.to_sq == board->en_passant_sq) {
        board->squares[move.to_sq - dir * 8] = (Piece){EMPTY, NONE};
    }

    board->squares[move.to_sq] = moving;
    board->squares[move.from_sq] = (Piece){EMPTY, NONE};

    if (move.promotion != EMPTY) {
        board->squares[move.to_sq].piece = move.promotion;
    }

    // castling
    if (moving.piece == KING && abs(move.to_sq - move.from_sq) == 2) {
        int base = moving.color == C_WHITE ? 0 : 56;
        if (move.to_sq == base + 6) {
            board->squares[base + 5] = board->squares[base + 7];
            board->squares[base + 7] = (Piece){EMPTY, NONE};
        } else {
            board->squares[base + 3] = board->squares[base + 0];
            board->squares[base + 0] = (Piece){EMPTY, NONE};
        }
    }

    // castling rights
    if (moving.piece == KING) {
        if (moving.color == C_WHITE) {
            board->w_castle_king = false;
            board->w_castle_queen = false;
        } else {
            board->b_castle_king = false;
            board->b_castle_queen = false;
        }
    }
    if (move.from_sq == 0  || move.to_sq == 0)  board->w_castle_queen = false;
    if (move.from_sq == 7  || move.to_sq == 7)  board->w_castle_king  = false;
    if (move.from_sq == 56 || move.to_sq == 56) board->b_castle_queen = false;
    if (move.from_sq == 63 || move.to_sq == 63) board->b_castle_king  = false;

    // en passant square for next turn
    if (moving.piece == PAWN && abs(move.to_sq - move.from_sq) == 16) {
        board->en_passant_sq = (move.from_sq + move.to_sq) / 2;
    } else {
        board->en_passant_sq = -1;
    }

    if (moving.piece == PAWN || captured.piece != EMPTY) {
        board->num_halfmoves = 0;
    } else {
        board->num_halfmoves++;
    }
    if (moving.color == C_BLACK) board->num_fullmoves++;

    board->side_to_move = moving.color == C_WHITE ? C_BLACK : C_WHITE;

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
    ptr = moves;
    generate_moves_raw(board);
    filter_illegal_moves(board);
    generate_castling_moves(board);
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

static void add_pawn_move(int from, int to) {
    int rank = to / 8;
    if (rank == 0 || rank == 7) {
        *ptr++ = (Move){from, to, QUEEN};
        *ptr++ = (Move){from, to, ROOK};
        *ptr++ = (Move){from, to, BISHOP};
        *ptr++ = (Move){from, to, KNIGHT};
    } else {
        *ptr++ = (Move){from, to, EMPTY};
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
        add_pawn_move(sq, single);

        // check for double push
        int double_push = sq + dir * 16;
        if (rank == start_rank && board->squares[double_push].piece == EMPTY) {
            add_pawn_move(sq, double_push);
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
            add_pawn_move(sq, target_sq);
        }

        // en passant
        if (target_sq == board->en_passant_sq) {
            add_pawn_move(sq, target_sq);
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

void generate_castling_moves(Board *board) {
    ColorType color = board->side_to_move;
    ColorType enemy = color == C_WHITE ? C_BLACK : C_WHITE;
    int base = color == C_WHITE ? 0 : 56;
    int king_sq = base + 4;

    if (board->squares[king_sq].piece != KING) return;
    if (board->squares[king_sq].color != color) return;
    if (sq_is_attacked(board, king_sq, enemy)) return;

    bool ks = color == C_WHITE ? board->w_castle_king : board->b_castle_king;
    bool qs = color == C_WHITE ? board->w_castle_queen : board->b_castle_queen;

    if (ks &&
        board->squares[base + 5].piece == EMPTY &&
        board->squares[base + 6].piece == EMPTY &&
        !sq_is_attacked(board, base + 5, enemy) &&
        !sq_is_attacked(board, base + 6, enemy)) {
        *ptr++ = (Move){king_sq, base + 6};
    }

    if (qs &&
        board->squares[base + 1].piece == EMPTY &&
        board->squares[base + 2].piece == EMPTY &&
        board->squares[base + 3].piece == EMPTY &&
        !sq_is_attacked(board, base + 3, enemy) &&
        !sq_is_attacked(board, base + 2, enemy)) {
        *ptr++ = (Move){king_sq, base + 2};
    }
}

void filter_illegal_moves(Board *board) {
    int color = board->side_to_move;
    int num = ptr - moves;
    Move legal[256];
    int count = 0;

    for (int i = 0; i < num; i++) {
        Board copy = *board;
        apply_move(&copy, moves[i]);

        if (!is_in_check(&copy, color)) {
            legal[count++] = moves[i];
        }
    }

    memcpy(moves, legal, count * sizeof(Move));
    ptr = moves + count;
}

int find_king(Board *board, int color) {
    for (int i = 0; i < 64; i++) {
        if (board->squares[i].piece == KING && (int)board->squares[i].color == color) return i;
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

GameState get_game_state(Board *board) {
    generate_moves(board);
    if (ptr != moves) return GAME_ONGOING;

    return is_in_check(board, board->side_to_move)
        ? GAME_CHECKMATE
        : GAME_STALEMATE;
}