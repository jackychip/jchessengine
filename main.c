#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "board.h"
#include "graphics.h"
#include "raylib.h"
#include "rules.h"
#include "perft.h"
#include "search.h"
#include "eval.h"
#include "selfplay.h"
#include "zobrist.h"
#include "tt.h"

#define ENGINE_COLOR C_BLACK

static void draw_observer(Board *board) {
    if (WindowShouldClose()) exit(0);

    static bool paused = false;
    if (IsKeyPressed(KEY_SPACE)) paused = !paused;

    BeginDrawing();
    draw_board(board);
    if (paused) {
        DrawText("PAUSED", 10, 10, 24, RED);
    }
    EndDrawing();

    while (paused) {
        if (WindowShouldClose()) exit(0);
        if (IsKeyPressed(KEY_SPACE)) paused = false;

        BeginDrawing();
        draw_board(board);
        DrawText("PAUSED", 10, 10, 24, RED);
        EndDrawing();
    }
}

int main(int argc, char** argv)
{   
    precompute_move_data();

    Board board;

    if (argc > 1 && strcmp(argv[1], "perft") == 0) {
        run_perft_tests();
        return 0;
    }

    if (argc > 1 && strcmp(argv[1], "match") == 0) {
        int games = (argc > 2) ? atoi(argv[2]) : 20;
        bool visual = (argc > 3 && strcmp(argv[3], "watch") == 0);

        if (visual) {
            InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "chess");
            SetTargetFPS(60);   
            init_graphics();
            run_match(games, 1, draw_observer);
            deinit_graphics();
            CloseWindow();
        } else {
            run_match(games, 0.25, NULL);
        }
        return 0;
    }

    // set_position(&board, "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    // MoveList l;
    // Board t = board;
    // t.side_to_move = C_WHITE;
    // generate_moves_raw(&t, &l, false);
    // printf("white raw: %d\n", l.count);

    // t.side_to_move = C_BLACK;
    // generate_moves_raw(&t, &l, false);
    // printf("black raw: %d\n", l.count);

    // printf("eval: %d\n", evaluate(&board));
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "jchess");
    
    precompute_move_data();
    init_zobrist();
    tt_init();

    init_board(&board);

    rep_clear();
    rep_push(board.hash);

    init_graphics();

    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        handle_input(&board);
       
        BeginDrawing();

            ClearBackground(RAYWHITE);
            draw_board(&board);

        EndDrawing();

        if (board.game_state == GAME_ONGOING && board.side_to_move == ENGINE_COLOR) {
            SearchResult r = search_position(&board, 64, 3.0);
            printf("depth %d  score %d  nodes %ld\n", r.depth, r.score, r.nodes);

            apply_move(&board, r.best_move);
            rep_push(board.hash);
            board.game_state = is_repetition(&board, 0)
                ? GAME_DRAW_REPETITION
                : get_game_state(&board);
        }
        
    }

    deinit_graphics();
    CloseWindow();

    return 0;
}