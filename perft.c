#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>
#include "board.h"
#include "rules.h"
#include "perft.h"

typedef struct {
    const char *name;
    const char *fen;
    int max_depth;
    long expected[6];   // index = depth, [0] unused
} PerftTest;

static const PerftTest tests[] = {
    { "start", "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",
      5, {0, 20, 400, 8902, 197281, 4865609} },

    { "kiwipete", "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
      4, {0, 48, 2039, 97862, 4085603, 0} },

    { "pos3", "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
      5, {0, 14, 191, 2812, 43238, 674624} },

    { "pos4", "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",
      4, {0, 6, 264, 9467, 422333, 0} },

    { "pos5", "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",
      4, {0, 44, 1486, 62379, 2103487, 0} },

    { "pos6", "r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10",
      4, {0, 46, 2079, 89890, 3894594, 0} },
};

long perft(Board *board, int depth) {
    if (depth == 0) return 1;

    MoveList list;
    generate_moves(board, &list);

    if (depth == 1) return list.count;

    long nodes = 0;
    for (int i = 0; i < list.count; i++) {
        Board copy = *board;
        apply_move(&copy, list.moves[i]);
        nodes += perft(&copy, depth - 1);
    }
    return nodes;
}

void perft_divide(Board *board, int depth) {
    MoveList list;
    generate_moves(board, &list);

    const char *promo_char = " nbrq";
    long total = 0;

    for (int i = 0; i < list.count; i++) {
        Move m = list.moves[i];

        Board copy = *board;
        apply_move(&copy, m);
        long n = perft(&copy, depth - 1);
        total += n;

        char buf[6];
        buf[0] = 'a' + m.from_sq % 8;
        buf[1] = '1' + m.from_sq / 8;
        buf[2] = 'a' + m.to_sq % 8;
        buf[3] = '1' + m.to_sq / 8;
        buf[4] = m.promotion == EMPTY ? '\0' : promo_char[m.promotion - 1];
        buf[5] = '\0';

        printf("%s: %ld\n", buf, n);
    }
    printf("\ntotal: %ld\n", total);
}

void run_perft_tests(void) {
    Board board;
    int failures = 0;

    for (size_t t = 0; t < sizeof(tests) / sizeof(tests[0]); t++) {
        printf("%s\n", tests[t].name);

        for (int d = 1; d <= tests[t].max_depth; d++) {
            set_position(&board, tests[t].fen);

            clock_t begin = clock();
            long got = perft(&board, d);
            double secs = (double)(clock() - begin) / CLOCKS_PER_SEC;

            long want = tests[t].expected[d];
            bool ok = got == want;
            if (!ok) failures++;

            printf("  depth %d: %10ld  %s", d, got, ok ? "ok" : "FAIL");
            if (!ok) printf(" (expected %ld)", want);
            if (secs > 0.05) printf("  [%.2fs, %.0f knps]", secs, got / secs / 1000.0);
            printf("\n");
        }
    }

    printf("\n%s\n", failures ? "FAILURES PRESENT" : "all passed");
}