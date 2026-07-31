#include <stdio.h>
#include <string.h>
#include "board.h"
#include "graphics.h"
#include "raylib.h"
#include "rules.h"
#include "perft.h"

int main(int argc, char** argv)
{   
    precompute_move_data();

    Board board;

    if (argc > 1 && strcmp(argv[1], "perft") == 0) {
        run_perft_tests();
        return 0;
    }
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "jchess");
    
    init_board(&board);
    precompute_move_data();

    init_graphics();

    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        handle_input(&board);
       
        BeginDrawing();

            ClearBackground(RAYWHITE);
            draw_board(&board);

        EndDrawing();
        
    }

    deinit_graphics();
    CloseWindow();

    return 0;
}