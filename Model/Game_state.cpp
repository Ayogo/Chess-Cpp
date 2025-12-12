class Game_state {
private:
    // Pieces types
    static constexpr int CASTLE_RIGHTS_MASK = 0b00000000000001111; // WQC | WKC | BQC | BKC
    static constexpr int WHITE_CASTLE_RIGHTS_MASK = 0b00000000000001100;
    static constexpr int BLACK_CASTLE_RIGHTS_MASK = 0b00000000000000011;
    static constexpr int EN_PASSANT_FILE_MASK = 0b00000000001110000;
    static constexpr int EN_PASSANT_AVAILABLE_MASK = 0b00000000010000000;
    static constexpr int PIECE_TAKEN_TYPE_MASK = 0b00000011100000000;
    static constexpr int TIME_SINCE_LAST_TAKEN_MASK = 0b11111100000000000;

    int game_state;

public:

    Game_state (int castle_rights = 0b1111, int en_passant_file = 0b000, int en_passant_availability = 0b0, int piece_taken_type = 0b000, int time_since_last_taken = 0b000000) {
        game_state = castle_rights | en_passant_file << 4 | en_passant_availability << 7 | piece_taken_type << 8 | time_since_last_taken << 11;
    }

    int get_game_state() { return game_state; }

    int get_castle_rights() { return game_state & CASTLE_RIGHTS_MASK; }

    int get_white_castle_rights() { return game_state & WHITE_CASTLE_RIGHTS_MASK; }

    int get_black_castle_rights() { return game_state & BLACK_CASTLE_RIGHTS_MASK; }
    
    int get_en_passant_file() { return (game_state & EN_PASSANT_FILE_MASK) >> 4; }
    
    bool is_en_passant_available() { return game_state & EN_PASSANT_AVAILABLE_MASK != 0; }
    
    int get_piece_taken_type() { return (game_state & PIECE_TAKEN_TYPE_MASK) >> 8; }
    
    int get_time_since_last_taken() { return (game_state & TIME_SINCE_LAST_TAKEN_MASK) >> 11; }
    
    void clear_white_castle() { game_state &= 0b1111111110011; }
    
    void clear_black_castle() { game_state &= 0b1111111111100; }
    
    void clear_white_queen_castle() { game_state &= 0b1111111110111; }
    
    void clear_white_king_castle() { game_state &= 0b1111111111011; }
    
    void clear_black_queen_castle() { game_state &= 0b1111111111101; }
    
    void clear_black_king_castle() { game_state &= 0b1111111111110; }

    void set_white_queen_castle() { game_state |= 0b0000000000001000;}

    void set_white_king_castle() { game_state |= 0b0000000000000100; }

    void set_black_queen_castle() { game_state |= 0b0000000000000010; }

    void set_black_king_castle() { game_state |= 0b0000000000000001; }
    
    void set_castle_rights(int castle_rights = 0b1111) { game_state = (game_state & 0b1111111110000) | castle_rights; }
    
    void set_en_passant_file(int file = 0b000) { game_state = (game_state & 0b1111110001111) | file << 4; }
    
    void set_en_passant_availability(int availability = 0b0) { game_state = (game_state & 0b1111101111111) | availability << 7; }
    
    void set_piece_taken_type(int piece_type = 0b000) { game_state = (game_state & 0b1100011111111) | piece_type << 8; }
    
    void reset_time_since_last_taken() { game_state &= 0b0011111111111; }
    
    void increment_time_since_last_taken() { game_state += 0b0100000000000; }
    
    void set_time_since_last_taken(int time_since_last_taken = 0b000000) { game_state = (game_state & 0b0011111111111) | time_since_last_taken << 11; }

};