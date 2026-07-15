typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } PieceType;
typedef enum { NONE, WHITE, BLACK } ColorType;

typedef struct {
    PieceType piece;
    ColorType color;
    char path_to_image[23];
} Piece;

typedef struct {
    Piece squares[64];
    ColorType side_to_move;
} Board;

void init_board(Board *board);
void display_board(Board *board);