#include <unordered_set>
#include <array>
#include <string>
#include <iostream>

int main() {
    std::array<int, 64> squares;

    std::string FEN = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

    int FEN_iterator = 0;
    int square_index = 63;

    std::string FEN_pieces = FEN.substr(0,FEN.find(" "));

    std::cout << FEN_pieces;
}


/*

int FEN_decomposed = FEN.split(" ")

        while square_index > -1:
            FEN_caracter = FEN_decomposed[0][FEN_iterator]
            if self.PIECES_TYPE_STR.__contains__(FEN_caracter):
                self.squares[square_index] = self.piece_from_name(FEN_caracter)
                square_index -= 1
            elif FEN_caracter.isdigit():
                square_index -= int(FEN_caracter)
            FEN_iterator += 1

        self.white_to_play = FEN_decomposed[1] == "w"

        castle_state = 0b1000 if FEN_decomposed[2].__contains__(
            "Q") else 0b0000
        if FEN_decomposed[2].__contains__("K"):
            castle_state += 0b0100
        if FEN_decomposed[2].__contains__("q"):
            castle_state += 0b0010
        if FEN_decomposed[2].__contains__("k"):
            castle_state += 0b0001
        self.game_state.set_castle_rights(castle_state)
        
        
        if not FEN_decomposed[-3] == "-":
            self.game_state.set_en_passant_file(self.ROW_LETTER.index(FEN_decomposed[-3][0]))
            self.game_state.set_en_passant_availability(0b1)
        else :
            self.game_state.set_en_passant_availability(0b0)

        self.game_state.set_time_since_last_taken(int(FEN_decomposed[-2]))

        self.turn_number = int(FEN_decomposed[-1])

        for square in range(64):
            if self.squares[square] & self.COLOR_MASK == self.WHITE:
                self.white_pieces.append(square)
                if self.squares[square] & self.PIECE_MASK == self.KING:
                    self.white_king = square
            elif self.squares[square] & self.COLOR_MASK == self.BLACK:
                self.black_pieces.append(square)
                if self.squares[square] & self.PIECE_MASK == self.KING:
                    self.black_king = square

        self.zobrist.create_zobrist_key(self)

*/