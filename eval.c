#include "board.h"
#include "eval.h"
#include "rules.h"

#include <stddef.h>
#include <stdio.h>

EvalVariant eval_variant = EVAL_BASE;
const int piece_values[7] = {0, 100, 320, 330, 500, 900, 0};

// how much each piece contributes to "still a middlegame"
static const int phase_weights[7] = {0, 0, 1, 1, 2, 4, 0};
#define TOTAL_PHASE 24   // 4 knights + 4 bishops + 4 rooks*2 + 2 queens*4

// endgame tables
static const int pst_king_eg[64] = {
    -50,-40,-30,-20,-20,-30,-40,-50,
    -30,-20,-10,  0,  0,-10,-20,-30,
    -30,-10, 20, 30, 30, 20,-10,-30,
    -30,-10, 30, 40, 40, 30,-10,-30,
    -30,-10, 30, 40, 40, 30,-10,-30,
    -30,-10, 20, 30, 30, 20,-10,-30,
    -30,-30,  0,  0,  0,  0,-30,-30,
    -50,-30,-30,-30,-30,-30,-30,-50
};

static const int pst_pawn_eg[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,
     80, 80, 80, 80, 80, 80, 80, 80,
     50, 50, 50, 50, 50, 50, 50, 50,
     30, 30, 30, 30, 30, 30, 30, 30,
     20, 20, 20, 20, 20, 20, 20, 20,
     10, 10, 10, 10, 10, 10, 10, 10,
     10, 10, 10, 10, 10, 10, 10, 10,
      0,  0,  0,  0,  0,  0,  0,  0
};

static const int pst_pawn[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,
     50, 50, 50, 50, 50, 50, 50, 50,
     10, 10, 20, 30, 30, 20, 10, 10,
      5,  5, 10, 25, 25, 10,  5,  5,
      0,  0,  0, 20, 20,  0,  0,  0,
      5, -5,-10,  0,  0,-10, -5,  5,
      5, 10, 10,-20,-20, 10, 10,  5,
      0,  0,  0,  0,  0,  0,  0,  0
};

static const int pst_knight[64] = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

static const int pst_bishop[64] = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5, 10, 10,  5,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0, 10, 10, 10, 10,  0,-10,
    -10, 10, 10, 10, 10, 10, 10,-10,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

static const int pst_rook[64] = {
      0,  0,  0,  0,  0,  0,  0,  0,
      5, 10, 10, 10, 10, 10, 10,  5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
     -5,  0,  0,  0,  0,  0,  0, -5,
      0,  0,  0,  5,  5,  0,  0,  0
};

static const int pst_queen[64] = {
    -20,-10,-10, -5, -5,-10,-10,-20,
    -10,  0,  0,  0,  0,  0,  0,-10,
    -10,  0,  5,  5,  5,  5,  0,-10,
     -5,  0,  5,  5,  5,  5,  0, -5,
      0,  0,  5,  5,  5,  5,  0, -5,
    -10,  5,  5,  5,  5,  5,  0,-10,
    -10,  0,  5,  0,  0,  0,  0,-10,
    -20,-10,-10, -5, -5,-10,-10,-20
};

static const int pst_king[64] = {
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -30,-40,-40,-50,-50,-40,-40,-30,
    -20,-30,-30,-40,-40,-30,-30,-20,
    -10,-20,-20,-20,-20,-20,-20,-10,
     20, 20,  0,  0,  0,  0, 20, 20,
     20, 30, 10,  0,  0, 10, 30, 20
};

static const int *pst[7] = {
    NULL, pst_pawn, pst_knight, pst_bishop, pst_rook, pst_queen, pst_king
};

static const int *pst_eg[7] = {
    NULL, pst_pawn_eg, pst_knight, pst_bishop, pst_rook, pst_queen, pst_king_eg
};

int evaluate(Board *board) {
    int mg = 0, eg = 0, phase = 0;

    for (int sq = 0; sq < 64; sq++) {
        Piece p = board->squares[sq];
        if (p.piece == EMPTY) continue;

        int idx = (p.color == C_WHITE) ? (sq ^ 56) : sq;
        int base = piece_values[p.piece];

        int mg_val = base + pst[p.piece][idx];
        int eg_val = base + pst_eg[p.piece][idx];

        if (p.color == C_WHITE) { mg += mg_val; eg += eg_val; }
        else                    { mg -= mg_val; eg -= eg_val; }

        phase += phase_weights[p.piece];
    }

    if (phase > TOTAL_PHASE) phase = TOTAL_PHASE;   // early promotions can exceed it

    int score = (mg * phase + eg * (TOTAL_PHASE - phase)) / TOTAL_PHASE;

    // mobility
    MoveList list;
    Board tmp = *board;

    tmp.side_to_move = C_WHITE;
    generate_moves_raw(&tmp, &list, false);
    int white_mobility = list.count;

    tmp.side_to_move = C_BLACK;
    generate_moves_raw(&tmp, &list, false);
    int black_mobility = list.count;

    score += (white_mobility - black_mobility) * 3;

    return (board->side_to_move == C_WHITE) ? score : -score;
}