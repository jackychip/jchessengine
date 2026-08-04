#ifndef TT_H
#define TT_H

#include <stdint.h>
#include "rules.h"

typedef enum { TT_EXACT, TT_ALPHA, TT_BETA } TTFlag;

typedef struct {
    uint64_t key;
    int16_t  score;
    int16_t  depth;
    uint8_t  flag;
    Move     best_move;
} TTEntry;

void tt_init(void);
void tt_clear(void);
bool tt_probe(uint64_t key, int depth, int alpha, int beta, int ply,
              int *score, Move *best_move);
void tt_store(uint64_t key, int depth, int score, TTFlag flag, int ply, Move best_move);

#endif