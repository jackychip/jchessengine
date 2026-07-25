#include "board.h"
#include "graphics.h"
#include "raylib.h"
#include "rules.h"

int main(void)
{   
    Board board;
    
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