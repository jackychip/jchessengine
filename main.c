#include "board.h"
#include "graphics.h"
#include "raylib.h"

Board board;

int main(void)
{   
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "jchess");
    
    init_board(&board);
    init_graphics();

    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
       
        BeginDrawing();

            ClearBackground(RAYWHITE);
            draw_board(&board);


        EndDrawing();
        
    }

    deinit_graphics();
    CloseWindow();

    return 0;
}