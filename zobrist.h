#ifndef ZOBRIST_H
#define ZOBRIST_H

#include <stdint.h>
#include "board.h"

extern uint64_t zob_piece[3][7][64];
extern uint64_t zob_side;
extern uint64_t zob_castle[4];
extern uint64_t zob_ep[8];

void init_zobrist(void);
uint64_t compute_hash(Board *board);

#endif