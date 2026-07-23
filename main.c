#include "board.h"
#include "graphics.h"
#include "raylib.h"

int main(void)
{   
    Board board;
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "jchess");
    
    init_board(&board);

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