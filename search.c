#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include "board.h"
#include "rules.h"
#include "eval.h"
#include "search.h"
#include "tt.h"

#define MATE_SCORE 30000
#define INF_SCORE 31000

static long nodes;
static clock_t start_time;
static double limit_secs;
static bool aborted;

static uint64_t rep_history[1024];
static int rep_count;

void rep_clear(void) { rep_count = 0; }
void rep_push(uint64_t hash) { rep_history[rep_count++] = hash; }
void rep_pop(void) { rep_count--; }

bool is_repetition(Board *board, int ply) {
    int seen = 0;
    int limit = rep_count - board->num_halfmoves;
    if (limit < 0) limit = 0;

    for (int i = rep_count - 2; i >= limit; i -= 2) {
        if (rep_history[i] == board->hash) {
            seen++;
            // inside the search, one repeat is enough to treat as a draw
            if (ply > 0 || seen >= 2) return true;
        }
    }
    return false;
}

static bool out_of_time(void) {
    if (!aborted && (nodes & 2047) == 0) {
        if ((double)(clock() - start_time) / CLOCKS_PER_SEC > limit_secs) {
            aborted = true;
        }
    }

    return aborted;
}

static void score_moves(Board *board, MoveList *list, int *scores, Move pv_move) {
    for (int i = 0; i < list->count; i++) {
        Move m = list->moves[i];
        int s = 0;

        if (m.from_sq == pv_move.from_sq && m.to_sq == pv_move.to_sq && m.promotion == pv_move.promotion) {
            s = 1000000;
        }
        else {
            PieceType victim = board->squares[m.to_sq].piece;
            if (victim != EMPTY) {
                PieceType attacker = board->squares[m.from_sq].piece;
                s = 10000 + piece_values[victim] * 10 - piece_values[attacker];
            }
            if (m.promotion != EMPTY) s += 9000 + piece_values[m.promotion];
        }

        scores[i] = s;
    }
}

// swap best move into start position
static void pick_move(MoveList *list, int *scores, int start) {
    int best = start;
    for (int i = start + 1; i < list->count; i++) {
        if (scores[i] > scores[best]) best = i;
    }
    if (best != start) {
        Move tm = list->moves[start];
        list->moves[start] = list->moves[best];
        list->moves[best] = tm;

        int ts = scores[start];
        scores[start] = scores[best];
        scores[best] = ts;
    }
}

static bool is_capture(Board *board, Move m) {
    if (board->squares[m.to_sq].piece != EMPTY) return true;
    return board->squares[m.from_sq].piece == PAWN && m.to_sq == board->en_passant_sq;
}

static int quiescence(Board *board, int alpha, int beta) {
    nodes++;
    if (out_of_time()) return 0;

    int stand_pat = evaluate(board);
    if (stand_pat >= beta) return beta;
    if (stand_pat > alpha) alpha = stand_pat;

    MoveList list;
    generate_moves(board, &list);

    int scores[256];
    score_moves(board, &list, scores, (Move){0, 0, EMPTY});

    for (int i = 0; i < list.count; i++) {
        pick_move(&list, scores, i);
        Move m = list.moves[i];

        if (!is_capture(board, m) && m.promotion == EMPTY) continue;

        Board copy = *board;
        apply_move(&copy, m);
        int score = -quiescence(&copy, -beta, -alpha);

        if (aborted) return 0;
        if (score >= beta) return beta;
        if (score > alpha) alpha = score;
    }

    return alpha;
}

static int negamax(Board *board, int depth, int alpha, int beta, int ply) {
    if (out_of_time()) return 0;

    if (ply > 0 && board->num_halfmoves >= 100) return 0;
    if (ply > 0 && is_repetition(board, ply)) return 0;

    int alpha_orig = alpha;
    Move tt_move = {0, 0, EMPTY};

    if (ply > 0) {
        int tt_score;
        if (tt_probe(board->hash, depth, alpha, beta, ply, &tt_score, &tt_move)) {
            return tt_score;
        }
    }

    if (depth == 0) return quiescence(board, alpha, beta);

    nodes++;

    MoveList list;
    generate_moves(board, &list);

    if (list.count == 0) {
        return is_in_check(board, board->side_to_move) ? -MATE_SCORE + ply : 0;
    }

    int scores[256];
    score_moves(board, &list, scores, tt_move);   // TT move ordered first

    int best = -INF_SCORE;
    Move best_move = list.moves[0];

    for (int i = 0; i < list.count; i++) {
        pick_move(&list, scores, i);

        Board copy = *board;
        apply_move(&copy, list.moves[i]);

        rep_push(copy.hash);
        int score = -negamax(&copy, depth - 1, -beta, -alpha, ply + 1);
        rep_pop();

        if (aborted) return 0;

        if (score > best) {
            best = score;
            best_move = list.moves[i];
        }
        if (score > alpha) alpha = score;
        if (alpha >= beta) break;
    }

    TTFlag flag = (best <= alpha_orig) ? TT_ALPHA
                : (best >= beta)       ? TT_BETA
                                       : TT_EXACT;
    tt_store(board->hash, depth, best, flag, ply, best_move);

    return best;
}

SearchResult search_position(Board *board, int max_depth, double time_limit) {
    nodes = 0;
    aborted = false;
    limit_secs = time_limit;
    start_time = clock();

    SearchResult result = {{0, 0, EMPTY}, 0, 0, 0};
    Move pv_move = {0, 0, EMPTY};

    for (int depth = 1; depth <= max_depth; depth++) {
        int alpha = -INF_SCORE;
        int best_score = -INF_SCORE;
        Move best_this_iter = {0, 0, EMPTY};

        MoveList list;
        generate_moves(board, &list);
        if (list.count == 0) break;

        int scores[256];
        score_moves(board, &list, scores, pv_move);

        for (int i = 0; i < list.count; i++) {
            pick_move(&list, scores, i);
            Move m = list.moves[i];

            Board copy = *board;
            apply_move(&copy, m);
            
            rep_push(copy.hash);
            int score = -negamax(&copy, depth - 1, -INF_SCORE, INF_SCORE, 1);
            rep_pop();

            if (aborted) break;

            if (score > best_score) {
                best_score = score;
                best_this_iter = m;
            }
            if (score > alpha) alpha = score;
        }

        if (aborted) break;

        pv_move = best_this_iter;
        result.best_move = best_this_iter;
        result.score = best_score;
        result.depth = depth;
    }

    result.nodes = nodes;
    return result;
}