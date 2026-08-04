#ifndef SELFPLAY_H
#define SELFPLAY_H

#include "board.h"

typedef void (*MatchObserver)(Board *board);

void run_match(int num_games, double secs_per_move, MatchObserver observer);

#endif