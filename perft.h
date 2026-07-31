#ifndef PERFT_H
#define PERFT_H

#include "board.h"

long perft(Board *board, int depth);
void perft_divide(Board *board, int depth);
void run_perft_tests(void);

#endif