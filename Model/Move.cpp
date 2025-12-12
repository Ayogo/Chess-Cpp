//To preserve memory during search, moves are stored as 16 bit numbers.
//The format is as follows:

//bit 0-5: from square (0 to 63)
//bit 6-11: to square (0 to 63)
//bit 12-15: flag

//flag meaning
//None = 0
//EnPassantCapture = 1
//Castling = 2
//PromoteToQueen = 3
//PromoteToKnight = 4
//PromoteToRook = 5
//PromoteToBishop = 6
//PawnTwoForward = 7

#include <array>

class Move {
private :

    int move;
    
    std::array<char, 8> ROW_LETTER = ["a", "b", "c", "d", "e", "f", "g", "h"];

public :

    Move (int start, int end, int flag = 0) {move = start | end << 6 | flag << 12;}
    Move (int start, int end) {move = start | end << 6;}
    Move (int move_int) {move = move_int;}

    int get_move_int () {return move_int;}

    int get_start () {return STARTING_SQUARE_MASK & move;}
    
    int get_end () {return (ENDING_SQUARE_MASK & move) >> 6;}
    
    int get_flag () {return move >> 12;}

    int get_promote_type () {
        switch (get_flag()) {
            case FLAG_PromoteToQueen : return QUEEN;
            case FLAG_PromoteToKnight : return KNIGHT;
            case FLAG_PromoteToRook : return ROOK;
            case FLAG_PromoteToBishop : return BISHOP;
        default: return EMPTY;
    }

    bool is_en_passant () {return get_flag() == FLAG_EnPassantCapture;}
    
    bool is_castling () {return get_flag() == FLAG_Castling;}
    
    bool is_queen_promote () {return get_flag() == FLAG_PromoteToQueen;}
    
    bool is_knight_promote () {return get_flag() == FLAG_PromoteToKnight;}
    
    bool is_rook_promote () {return get_flag() == FLAG_PromoteToRook;}
    
    bool is_bishop_promote () {return get_flag() == FLAG_PromoteToBishop;}

    bool is_promote () return {return get_flag() & FLAG_Promote != 0;}
    
    bool is_double_push () {return get_flag() == FLAG_PawnTwoForward;}

}
    
/*
    def __str__(self) -> str: return self.square_name(self.get_start()) + self.square_name(self.get_end()) + " | " + str(bin(self.get_flag()))
    
    def square_name(self, square) -> str: return self.ROW_LETTER[7 - square % 8] + str((square // 8) + 1)
    
    */