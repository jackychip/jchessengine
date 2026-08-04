#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "rules.h"
#include "graphics.h"
#include "raylib.h"
#include "board.h"
#include "search.h"

const int SCREEN_HEIGHT = 600;
const int SCREEN_WIDTH = 600;
const int PIECE_SIZE = 65;

static MoveList legal_moves;
InputState input_state = { 0, -1, {EMPTY, NONE}, false, {0, 0, EMPTY} };
Texture2D piece_textures[3][7];

static const PieceType promo_options[4] = {QUEEN, ROOK, BISHOP, KNIGHT};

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
    if (board->game_state != GAME_ONGOING) return;

    int sq_height = SCREEN_HEIGHT / 8;
    int sq_width = SCREEN_WIDTH / 8;

    Vector2 mouse = GetMousePosition();
    int file = (int) mouse.x / sq_width;
    int rank = 7 - (int) mouse.y / sq_height;
    int square = rank * 8 + file;

    bool in_bounds = file >= 0 && file <= 7 && rank >= 0 && rank <= 7;

    if (input_state.promoting) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            int to = input_state.pending_move.to_sq;
            int step = (to / 8 == 7) ? -8 : 8;

            for (int i = 0; i < 4; i++) {
                if (in_bounds && square == to + step * i) {
                    input_state.pending_move.promotion = promo_options[i];
                    apply_move(board, input_state.pending_move);
                    board->game_state = get_game_state(board);
                    break;
                }
            }
            input_state.promoting = false;   // click off the picker cancels
        }
        return;
    }

    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && in_bounds) {
        Piece piece = board->squares[square];
        if (piece.piece != EMPTY && piece.color == board->side_to_move) {
            input_state.dragging = 1;
            input_state.from_square = square;
            input_state.held_piece = piece;

            generate_moves(board, &legal_moves);

            // board->squares[square] = (Piece){EMPTY, NONE};
        }
    }

    if(IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && input_state.dragging) {
        input_state.dragging = 0;

        if (in_bounds) {
            for (int i = 0; i < legal_moves.count; i++) {
                Move m = legal_moves.moves[i];
                if (m.from_sq == input_state.from_square && m.to_sq == square) {
                    if (m.promotion != EMPTY) {
                        input_state.promoting = true;
                        input_state.pending_move = m;
                    } else {
                        apply_move(board, m);
                        rep_push(board->hash);
                        board->game_state = is_repetition(board, 0)
                            ? GAME_DRAW_REPETITION
                            : get_game_state(board);
                    }
                    break;
                }
            }
        }

        input_state.held_piece = (Piece){EMPTY, NONE};
        input_state.from_square = -1;
        legal_moves.count = 0;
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

    if (input_state.dragging) {
        for (int i = 0; i < legal_moves.count; i++) {
            if (legal_moves.moves[i].from_sq == input_state.from_square) {
                int to = legal_moves.moves[i].to_sq;

                bool already = false;
                for (int j = 0; j < i; j++) {
                    if (legal_moves.moves[j].from_sq == input_state.from_square && legal_moves.moves[j].to_sq == to) {
                        already = true;
                        break;
                    }
                }
                if (already) continue;

                int f = to % 8;
                int r = to / 8;
                DrawRectangle(sq_width * f, sq_height * (7 - r), sq_width, sq_height,
                              (Color){0, 255, 0, 80});
            }
        }
    }

    for (int i = 0; i < 64; i++) {
        if (input_state.dragging && i == input_state.from_square) continue;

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

    if (input_state.promoting) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){0, 0, 0, 120});

        int to = input_state.pending_move.to_sq;
        int step = (to / 8 == 7) ? -8 : 8;
        ColorType color = (to / 8 == 7) ? C_WHITE : C_BLACK;

        for (int i = 0; i < 4; i++) {
            int sq = to + step * i;
            int x = sq_width * (sq % 8);
            int y = sq_height * (7 - sq / 8);

            DrawRectangle(x, y, sq_width, sq_height, RAYWHITE);
            DrawRectangleLines(x, y, sq_width, sq_height, GRAY);

            Texture2D t = piece_textures[color][promo_options[i]];
            DrawTexture(t, x + (sq_width - PIECE_SIZE) / 2,
                           y + (sq_height - PIECE_SIZE) / 2, WHITE);
        }
    }

    if (board->game_state != GAME_ONGOING) {
        const char *text;
        switch (board->game_state) {
            case GAME_CHECKMATE:
                text = board->side_to_move == C_WHITE ? "Black wins" : "White wins";
                break;
            case GAME_STALEMATE:       text = "Stalemate"; break;
            case GAME_DRAW_REPETITION: text = "Draw - repetition"; break;
            case GAME_DRAW_FIFTY:      text = "Draw - 50 move rule"; break;
            case GAME_DRAW_MATERIAL:   text = "Draw - insufficient material"; break;
            default:                   text = ""; break;
        }

        DrawRectangle(0, SCREEN_HEIGHT / 2 - 40, SCREEN_WIDTH, 80, (Color){0, 0, 0, 180});
        int w = MeasureText(text, 40);
        DrawText(text, (SCREEN_WIDTH - w) / 2, SCREEN_HEIGHT / 2 - 20, 40, RAYWHITE);
    }

}

void deinit_graphics() {
    for (int color = C_WHITE; color <= C_BLACK; color++) {
        for (int type = PAWN; type <= KING; type++) {
            UnloadTexture(piece_textures[color][type]);
        }
    }
}   

