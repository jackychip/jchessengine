#include "zobrist.h"

uint64_t zob_piece[3][7][64];
uint64_t zob_side;
uint64_t zob_castle[4];
uint64_t zob_ep[8];

static uint64_t rng_state;

static uint64_t next_rand(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return rng_state;
}

void init_zobrist(void) {
    rng_state = 0x9E3779B97F4A7C15ULL;

    for (int c = 0; c < 3; c++)
        for (int p = 0; p < 7; p++)
            for (int s = 0; s < 64; s++)
                zob_piece[c][p][s] = next_rand();

    zob_side = next_rand();
    for (int i = 0; i < 4; i++) zob_castle[i] = next_rand();
    for (int i = 0; i < 8; i++) zob_ep[i] = next_rand();
}

uint64_t compute_hash(Board *board) {
    uint64_t h = 0;

    for (int sq = 0; sq < 64; sq++) {
        Piece p = board->squares[sq];
        if (p.piece != EMPTY) h ^= zob_piece[p.color][p.piece][sq];
    }

    if (board->side_to_move == C_BLACK) h ^= zob_side;

    if (board->w_castle_king)  h ^= zob_castle[0];
    if (board->w_castle_queen) h ^= zob_castle[1];
    if (board->b_castle_king)  h ^= zob_castle[2];
    if (board->b_castle_queen) h ^= zob_castle[3];

    if (board->en_passant_sq >= 0) h ^= zob_ep[board->en_passant_sq % 8];

    return h;
}