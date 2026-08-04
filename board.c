#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "raylib.h"
#include "zobrist.h"
#include "board.h"

void init_board(Board *board) {

    // board->squares[0] = (Piece){ROOK, C_WHITE};
    // board->squares[1] = (Piece){KNIGHT, C_WHITE};
    // board->squares[2] = (Piece){BISHOP, C_WHITE};
    // board->squares[3] = (Piece){QUEEN, C_WHITE};
    // board->squares[4] = (Piece){KING, C_WHITE,};
    // board->squares[5] = (Piece){BISHOP, C_WHITE};
    // board->squares[6] = (Piece){KNIGHT, C_WHITE};
    // board->squares[7] = (Piece){ROOK, C_WHITE};

    // for (int i = 8; i <= 15; i++) {
    //     board->squares[i] = (Piece){PAWN, C_WHITE};
    // }

    // for (int i = 16; i < 47; i++) {
    //     board->squares[i] = (Piece){EMPTY, NONE};
    // }

    // for (int i = 48; i <= 55; i++) {
    //     board->squares[i] = (Piece){PAWN, C_BLACK};
    // }

    // board->squares[56] = (Piece){ROOK, C_BLACK};
    // board->squares[57] = (Piece){KNIGHT, C_BLACK};
    // board->squares[58] = (Piece){BISHOP, C_BLACK};
    // board->squares[59] = (Piece){QUEEN, C_BLACK};
    // board->squares[60] = (Piece){KING, C_BLACK};
    // board->squares[61] = (Piece){BISHOP, C_BLACK};
    // board->squares[62] = (Piece){KNIGHT, C_BLACK};
    // board->squares[63] = (Piece){ROOK, C_BLACK};

    // board->side_to_move = C_WHITE;

    for (int i = 0; i < 64; i++) {
        board->squares[i] = (Piece){EMPTY, NONE};
    }

    board->side_to_move = C_WHITE;

    board->w_castle_king = false;
    board->w_castle_queen = false;
    board->b_castle_king = false;
    board->b_castle_queen = false;

    char fen[] = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
    load_position_from_fen(board, fen);
}

int get_piece_from_char(char c) {
    if (c == 'k') return KING;
    if (c == 'q') return QUEEN;
    if (c == 'r') return ROOK;
    if (c == 'b') return BISHOP;
    if (c == 'n') return KNIGHT;
    if (c == 'p') return PAWN;

    return NONE;
}

void load_position_from_fen(Board *board, char fen[128]) {

    char *token = strtok(fen, " ");
    char c = token[0];

    int file = 0;
    int rank = 7;

    size_t i = 1;

    while (c != '\0') {
        // printf("%c\n", c);
        if (c == '/') {
            file = 0;
            rank--;
        } else {
            if (isdigit(c)) {
                file += c - '0';
            } else {
                int color = isupper(c) ? C_WHITE : C_BLACK;
                int piece = get_piece_from_char(tolower(c));
                board->squares[rank*8+file] = (Piece){piece, color};
                file++;
            }
        }
        c = token[i];
        i++;
    }

    token = strtok(NULL, " ");
    board->side_to_move = token[0] == 'w' ? C_WHITE : C_BLACK;

    token = strtok(NULL, " ");
    for (int i = 0; token[i] != '\0'; i++) {
        if (token[i] == 'K') board->w_castle_king = true;
        if (token[i] == 'Q') board->w_castle_queen = true;
        if (token[i] == 'k') board->b_castle_king = true;
        if (token[i] == 'q') board->b_castle_queen = true;
    }

    token = strtok(NULL, " ");
    if (token[0] == '-') {
        board->en_passant_sq = -1;
    } else {
        int ep_file = token[0] - 'a';
        int ep_rank = token[1] - '1';
        board->en_passant_sq = ep_rank * 8 + ep_file;
    }

    token = strtok(NULL, " ");
    board->num_halfmoves = atoi(token);

    token = strtok(NULL, " ");
    board->num_fullmoves = atoi(token);

    board->game_state = GAME_ONGOING;

}

void set_position(Board *board, const char *fen) {
    for (int i = 0; i < 64; i++) {
        board->squares[i] = (Piece){EMPTY, NONE};
    }
    char buf[128];
    strncpy(buf, fen, sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    load_position_from_fen(board, buf);
    board->hash = compute_hash(board);
}