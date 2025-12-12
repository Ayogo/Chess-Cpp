#include <array>
#include <utility>
#include <ranges>
#include <random>
#include <cmath>

#include "Constants.cpp"
#include "Board.cpp"

class Zobrist { //Les types ne sont pas encore optimisés.
public :
    
    static constexpr int BIT_DIM = 64;

    // Same seed as Boychesser : https://github.com/analog-hors/Boychesser/blob/main/Chess-Challenge/src/Framework/Chess/Board/Zobrist.cs
    static constexpr int INIT = 0b1110000010000000101101100;

    Zobrist () {
        
        // create the random engine used to produced random number to use on the zobrist key.
        std::random_device random_device; // create the random engine
        std::mt19937 gen(random_device); // seed the random engine
        std::uniform_int_distribution<> dist(1, std::pow(2, BIT_DIM)); // initiate the distribution over the range

        for (int square = 0; square < 64; ++square) {
            for (int colored_piece : COLORED_PIECES_TYPES) {
                HASH_TABLE[square*12+piece_to_index(colored_piece)] = dist(gen);
            }
        }

        EN_PASSANT_AVAILABLE = dist(gen);
        for (int file = 0; file < 8; ++file) {EN_PASSANT_FILE[file] = dist(gen);}
        SIDE_TO_PLAY = dist(gen);
        for (int castle_rights = 0; castle_rights < 16; ++castle_rights) {CASTLE_STATE[castle_rights] = dist(gen);}
        
        zobrist_key = INIT;
    }

    int get_zobrist_key () { return zobrist_key; }

    void update_zobrist_key (int square, int piece) {
        zobrist_key ^= HASH_TABLE[square*12 + piece_to_index(piece)];
    }

    void update_zobrist_key_en_pasant (int file) {
        zobrist_key ^= EN_PASSANT_FILE[file];
    }

    void update_zobrist_key_side_to_play () {
        zobrist_key ^= SIDE_TO_PLAY;
    }
    void update_zobrist_key_castle_rights (int castle_rights) {
        zobrist_key ^= CASTLE_STATE[castle_rights];
    }

    void update_zobrist_key_en_passant_availability () {
        zobrist_key ^= EN_PASSANT_AVAILABLE;
    }

private:

    std::array<int, 64*12> HASH_TABLE;

    int EN_PASSANT_AVAILABLE;
    std::array<int, 8> EN_PASSANT_FILE;
    int SIDE_TO_PLAY;
    std::array<int, 16> CASTLE_STATE;

    int zobrist_key;

    constexpr int piece_to_index(int piece) {
        if (piece & COLOR_MASK == BLACK) {return piece & PIECE_MASK - 1;}
        else {return 5 + piece & PIECE_MASK;}
    }
    
    void create_zobrist_key(Board board) {
        for (int square = 0; square < 64; ++square) {
            if (board.squares[square] != EMPTY) {
                zobrist_key ^= HASH_TABLE[square*12+piece_to_index(board.squares[square])];
            }
        }

        if (board.is_en_passant_available()) {zobrist_key ^= EN_PASSANT_AVAILABLE;}
        zobrist_key ^= EN_PASSANT_FILE[board.game_state.get_en_passant_file()];
        if (!board.white_to_play) {zobrist_key ^= SIDE_TO_PLAY;}
        zobrist_key ^= CASTLE_STATE[board.game_state.get_castle_rights()];
    }

    void create_zobrist_key (Board board) [
        for (int square = 0; square < 64; ++square) {
            if (board.squares[square] != EMPTY) {
                zobrist_key ^= HASH_TABLE[12*square + piece_to_index(board.squares[square])];
            }
        }
        if (board.is_en_passant_available()) {
            zobrist_key ^= EN_PASSANT_AVAILABLE;
        }
        zobrist_key ^= EN_PASSANT_FILE[board.get_en_passant_file()];
        if (!board.white_to_play) {
            zobrist_key ^= SIDE_TO_PLAY;
        }
        zobrist_key ^= CASTLE_STATE[board.get_castle_rights()];
    ]

    

    void set_zobrist_key (int next_key) {
        zobrist_key = next_key;
    }
    
};