#ifndef SEARCH_H
#define SEARCH_H

#include "board.h"
#include "rules.h"

typedef struct {
    Move best_move;
    int score;
    int depth;
    long nodes;
} SearchResult;

SearchResult search_position(Board *board, int max_depth, double time_limit);

void rep_push(uint64_t hash);
void rep_pop(void);
void rep_clear(void);
bool is_repetition(Board *board, int ply);

#endif