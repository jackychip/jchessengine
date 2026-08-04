#ifndef EVAL_H
#define EVAL_H

#include "board.h"

typedef enum { EVAL_BASE, EVAL_TEST } EvalVariant;

extern EvalVariant eval_variant;
extern const int piece_values[7];

int evaluate(Board *board);

#endif