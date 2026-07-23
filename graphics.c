#include <stddef.h>
#include <stdio.h>
#include "graphics.h"
#include "raylib.h"
#include "board.h"
#include "rules.h"

const int SCREEN_HEIGHT = 600;
const int SCREEN_WIDTH = 600;
const int PIECE_SIZE = 65;

InputState input_state = { 0, -1, {EMPTY, NONE} };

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

void handle_input(Board *board) {
    int sq_height = SCREEN_HEIGHT / 8;
    int sq_width = SCREEN_WIDTH / 8;

    Vector2 mouse = GetMousePosition();
    int file = (int) mouse.x / sq_width;
    int rank = 7 - (int) mouse.y / sq_height;
    int square = rank * 8 + file;

    bool in_bounds = file >= 0 && file <= 7 && rank >= 0 && rank <= 7;

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && in_bounds) {
        Piece piece = board->squares[square];
        if (piece.piece != EMPTY) {
            input_state.dragging = 1;
            input_state.from_square = square;
            input_state.held_piece = piece;

            board->squares[square] = (Piece){EMPTY, NONE};
        }
    }

    if(IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && input_state.dragging) {
        input_state.dragging = 0;
        if (in_bounds) {
            board->squares[square] = input_state.held_piece;
        } 
        else {
            board->squares[input_state.from_square] = input_state.held_piece;
        }

        input_state.held_piece = (Piece) {EMPTY, NONE};
        input_state.from_square = -1;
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

    if(input_state.dragging) {
        Texture2D texture = piece_textures[input_state.held_piece.color][input_state.held_piece.piece];
        Vector2 mouse = GetMousePosition();

        DrawTexture(texture, (int)mouse.x - texture.width  / 2, (int)mouse.y - texture.height / 2, WHITE);
    }

}


void deinit_graphics() {
    for (int color = C_WHITE; color <= C_BLACK; color++) {
        for (int type = PAWN; type <= KING; type++) {
            UnloadTexture(piece_textures[color][type]);
        }
    }
}   

