#include <array>

// Pieces names
static constexpr std::array<const char, 12> PIECES_TYPE_STR = {'K', 'Q', 'R', 'B', 'N', 'P', 'k', 'q', 'r', 'b', 'n', 'p'};

// Pieces types
static constexpr short PIECE_MASK = 0b00111;
static constexpr short EMPTY = 0b000;
static constexpr short KING = 0b001;
static constexpr short QUEEN = 0b010;
static constexpr short ROOK = 0b011;
static constexpr short BISHOP = 0b100;
static constexpr short KNIGHT = 0b101;
static constexpr short PAWN = 0b110;

// Colors
static constexpr short COLOR_MASK = 0b11000;
static constexpr short BLACK = 0b01000;
static constexpr short WHITE = 0b10000;

// Pieces type catalogue
static constexpr std::array<const short, 12> COLORED_PIECES_TYPES = {
    BLACK | KING,
    BLACK | QUEEN,
    BLACK | ROOK,
    BLACK | BISHOP,
    BLACK | KNIGHT,
    BLACK | PAWN,
    WHITE | KING,
    WHITE | QUEEN,
    WHITE | ROOK,
    WHITE | BISHOP,
    WHITE | KNIGHT,
    WHITE | PAWN
};

// Piece value function
static int material_value(short piece_type) {
    // Set as a function and not a dictionnary to save space and optimize runtime
    switch (piece_type) {
        case KING: return 500;
        case QUEEN: return 9;
        case ROOK: return 5;
        case BISHOP: return 3;
        case KNIGHT: return 3;
        case PAWN: return 1;
        default: return 0;
    }
}

// Row letter array
static constexpr std::array<const char, 8> ROW_LETTER = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};

// Pieces movement vectors
static constexpr std::array<const short, 8> KING_VECTOR = {1, 9, 8, 7, -1, -9, -8, -7};
static constexpr std::array<const short, 4> ROOK_VECTOR = {1, 8, -1, -8};
static constexpr std::array<const short, 4> BISHOP_VECTOR = {7, 9, -7, -9};

// Promotion choise array
static constexpr std::array<const char, 4> VALID_PROMOTE_CHOICE = {'Q', 'N', 'R', 'B'};

// Move bit masks
static constexpr int STARTING_SQUARE_MASK = 0b000000000111111;
static constexpr int ENDING_SQUARE_MASK = 0b000111111000000;
static constexpr int FLAG_MASK = 0b111000000000000;

static constexpr short FLAG_None = 0b000;
static constexpr short FLAG_EnPassantCapture = 0b001;
static constexpr short FLAG_Castling = 0b010;
static constexpr short FLAG_PawnTwoForward = 0b011;
static constexpr short FLAG_Promote = 0b100;
static constexpr short FLAG_PromoteToQueen = 0b100;
static constexpr short FLAG_PromoteToKnight = 0b101;
static constexpr short FLAG_PromoteToRook = 0b110;
static constexpr short FLAG_PromoteToBishop = 0b111;