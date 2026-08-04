#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "tt.h"

#define TT_SIZE (1 << 22)   // 4M entries, ~64MB
#define TT_MASK (TT_SIZE - 1)

#define MATE_SCORE 31000

static TTEntry *table;

void tt_init(void) {
    table = calloc(TT_SIZE, sizeof(TTEntry));
}

void tt_clear(void) {
    memset(table, 0, TT_SIZE * sizeof(TTEntry));
}

bool tt_probe(uint64_t key, int depth, int alpha, int beta, int ply,
              int *score, Move *best_move) {
    TTEntry *e = &table[key & TT_MASK];

    if (e->key != key) return false;

    *best_move = e->best_move;   // usable for ordering even if depth is too shallow

    if (e->depth < depth) return false;

    int s = e->score;

    // mate scores are stored relative to the entry, not the root
    if (s > MATE_SCORE - 1000) s -= ply;
    else if (s < -MATE_SCORE + 1000) s += ply;

    if (e->flag == TT_EXACT) { *score = s; return true; }
    if (e->flag == TT_ALPHA && s <= alpha) { *score = alpha; return true; }
    if (e->flag == TT_BETA  && s >= beta)  { *score = beta;  return true; }

    return false;
}

void tt_store(uint64_t key, int depth, int score, TTFlag flag, int ply, Move best_move) {
    TTEntry *e = &table[key & TT_MASK];

    // prefer deeper searches, but always replace a different position
    if (e->key == key && e->depth > depth) return;

    if (score > MATE_SCORE - 1000) score += ply;
    else if (score < -MATE_SCORE + 1000) score -= ply;

    e->key = key;
    e->score = (int16_t)score;
    e->depth = (int16_t)depth;
    e->flag = (uint8_t)flag;
    e->best_move = best_move;
}