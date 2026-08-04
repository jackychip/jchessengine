#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "board.h"
#include "rules.h"
#include "eval.h"
#include "search.h"
#include "selfplay.h"

#define MAX_PLIES 300

static const char *START_FEN =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// 0 = draw, 1 = white wins, -1 = black wins
static int play_game(double secs, EvalVariant white_eval,
                     EvalVariant black_eval, int random_plies, MatchObserver observer) {
    Board board;
    set_position(&board, START_FEN);
    rep_clear();
    rep_push(board.hash);
    for (int ply = 0; ply < MAX_PLIES; ply++) {
        Move chosen;

        if (ply < random_plies) {
            MoveList list;
            generate_moves(&board, &list);
            if (list.count == 0) break;
            chosen = list.moves[rand() % list.count];
        } else {
            eval_variant = (board.side_to_move == C_WHITE) ? white_eval : black_eval;
            SearchResult r = search_position(&board, 64, secs);
            chosen = r.best_move;
        }

        apply_move(&board, chosen);
        rep_push(board.hash);

        board.game_state = is_repetition(&board, 0)
            ? GAME_DRAW_REPETITION
            : get_game_state(&board);

        if (observer) observer(&board);

        if (board.game_state != GAME_ONGOING) break;
    }

    if (board.game_state == GAME_CHECKMATE) {
        // side_to_move is the one that got mated
        return board.side_to_move == C_WHITE ? -1 : 1;
    }
    return 0;
}

void run_match(int num_games, double secs_per_move, MatchObserver observer) {
    int wins = 0, losses = 0, draws = 0;

    for (int g = 0; g < num_games; g++) {
        // alternate colors so opening advantage cancels out
        bool test_is_white = (g % 2 == 0);

        EvalVariant w = test_is_white ? EVAL_TEST : EVAL_BASE;
        EvalVariant b = test_is_white ? EVAL_BASE : EVAL_TEST;

        srand(g / 2);   // paired games share an opening
        int result = play_game(secs_per_move, w, b, 8, observer);

        int test_result = test_is_white ? result : -result;

        if (test_result > 0) wins++;
        else if (test_result < 0) losses++;
        else draws++;

        printf("game %3d: %+d   (W %d  L %d  D %d)\n", g + 1, test_result, wins, losses, draws);
        fflush(stdout);
    }

    double score = (wins + 0.5 * draws) / num_games;
    printf("\ntest scored %.1f%% (%d-%d-%d)\n", score * 100.0, wins, losses, draws);
}