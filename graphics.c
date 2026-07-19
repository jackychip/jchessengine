#include <stddef.h>
#include <stdio.h>
#include "graphics.h"
#include "raylib.h"
#include "board.h"

const int SCREEN_HEIGHT = 600;
const int SCREEN_WIDTH = 600;
const int PIECE_SIZE = 65;

void init_graphics() {
    const char *paths[3][7] = {
        { NULL, NULL, NULL, NULL, NULL, NULL, NULL }, 
        {
            NULL,
            "assets/white_pawn.png",
            "assets/white_knight.png",
            "assets/white_bishop.png",
            "assets/white_rook.png",
            "assets/white_queen.png",
            "assets/white_king.png",
        },
        {
            NULL,
            "assets/black_pawn.png",
            "assets/black_knight.png",
            "assets/black_bishop.png",
            "assets/black_rook.png",
            "assets/black_queen.png",
            "assets/black_king.png",
        }
    };

    for (int color = C_WHITE; color <= C_BLACK; color++) {
        for (int type = PAWN; type <= KING; type++) {
            Image img = LoadImage(paths[color][type]);
            ImageResize(&img, PIECE_SIZE, PIECE_SIZE);
            piece_textures[color][type] = LoadTextureFromImage(img);
            UnloadImage(img);
        }
    }
}

void draw_board(Board *board) {

    Color board_green = GetColor(0x739552ff);
    Color board_white = GetColor(0xEBECD0ff);

    int sq_height = SCREEN_HEIGHT / 8;
    int sq_width = SCREEN_WIDTH / 8;

    for (int i = 0; i < 64; i++) {
        DrawRectangle(sq_width*(i%8), sq_height*(i/8), sq_width, sq_height, (i/8)%2 == 0 ? (i%2 == 0 ? board_white : board_green) : (i%2 == 0 ? board_green : board_white));
    }

    for (int i = 0; i < 64; i++) {
        Piece piece = board->squares[i];
        if (piece.piece == EMPTY) continue;

        Texture2D texture = piece_textures[piece.color][piece.piece];
        int x = sq_width * (i%8) + (sq_width - PIECE_SIZE) / 2;
        int y = sq_height * (7 - (i / 8)) + (sq_height - PIECE_SIZE) / 2;
        DrawTexture(texture, x, y, WHITE);
    }

}

void deinit_graphics() {
    for (int color = C_WHITE; color <= C_BLACK; color++) {
        for (int type = PAWN; type <= KING; type++) {
            UnloadTexture(piece_textures[color][type]);
        }
    }
}   

