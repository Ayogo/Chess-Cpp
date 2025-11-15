#include <array>
#include <vector>
#include <unordered_set>

#include "Constants.cpp"
#include "Game_state.cpp"

class Board {
public:
    
    std::array<int, 64> squares;
    bool white_to_play;
    int white_king;
    int black_king;
    std::vector<int> white_pieces;
    std::vector<int> black_pieces;

    //  Store : time since last piece taken |if the last move was double push | wich file does the last move ended | wich castle is available : WQS | WKS | BQS | QKS
    Game_state game_state;
    std::vector<int> game_state_history;
    std::vector<int> move_history;

    int turn_number;
    
    Zobrist zobrist;
    std::vector<int> zobrist_key_history; //VERIFIER QUE INT EST LE BON TYPE DE VARIABLE

    Board () {
        for (int square = 0; square < 64; ++square) {squares[square] = EMPTY;}
        white_to_play = true;
        white_king = -1;
        black_king = -1;
        white_pieces = {};
        black_pieces = {};

        game_state = Game_state();
        game_state_history = {};
        move_history = {};

        turn_number = 0;

        zobrist = Zobrist();
        zobrist_key_history = {};
    }

    std::vector<int> get_colored_pieces (int color) {
        if (color == WHITE) {return white_pieces;}
        else {return black_pieces;}
    }

    int get_piece_color (int coordonate) {
        return squares[coordonate];
    }

    int get_opposite_color (int color) {
        return color ^ COLOR_MASK;
    }

    int piece (int color, int piece_type) {
        return color | piece_type;
    }

    int get_white_material () {
        int material = 0;
        for (int& piece : white_pieces) {material += material_value(piece);}
        return material;
    }

    int get_black_material () {
        int material = 0;
        for (int& piece : black_pieces) {material += material_value(piece);}
        return material;
    }

    bool is_en_passant_available () {
        return game_state.is_en_passant_available();
    }

    int get_castle_rights () {
        return game_state.get_castle_rights();
    }

    int get_en_passant_file () {
        return game_state.get_en_passant_file();
    }

    bool is_attacked(int square, int defending_color) { // à modifier (vérifier uniquement les données utiles)
        std::vector<int> attacking_pieces;
        if (defending_color == WHITE) {attacking_pieces = black_pieces;}
        else {attacking_pieces = white_pieces;}

        int column = square % 8;
        int row = square / 8;

        for (vector : ROOK_VECTOR) {
            int piece = EMPTY;
            int vector = 0;
            while ((square + vector) / 8 == row && (square + vector) % 8 == column) { // vérifier tour / dame sur la ligne à gauche
                ++vector;
                piece = squares[square + vector]
                if (piece == EMPTY) {continue;}
                if (piece && COLOR_MASK == defending_color) {break;}
                if (piece && PIECE_MASK == ROOK) {return true;} // Ces deux instruction pourraient être réunies en une seul avec un format de bitboard spécial
                if (piece && PIECE_MASK == QUEEN) {return true;}
            }
        }

        

        for (piece : attacking_pieces) {
            std::vector<int> attacked_squares = get_movable_squares(piece);
            for (int& attacked_square : attacked_squares) {
                if (attacked_square == square) {
                    return true;
                }
            }
        }

        return false;
    }

    std::vector<int> get_movable_squares (int coodonate) {
        int piece_type = squares[coodonate] & PIECE_MASK;
        switch (piece_type) {
            case PAWN : return get_pawn_movable_squares(coordonate);
            case KNIGHT : return get_knight_movable_squares(coordonate);
            case BISHOP : return get_bishop_movable_squares(coordonate);
            case ROOK : return get_rook_movable_squares(coordonate);
            case KING : return get_king_movable_squares(coordonate);
            case QUEEN : return get_queen_movable_squares(coordonate);
        default: return {};
        }
    }
    
    std::vector<int> get_king_movable_squares (int coordonate) {
        // Va falloir optimiser la création de la variable "unsafe_square" pour ne pas avoir à iterer la fonction "get_movable_square"
            // au final uniquement 3 cases nous intéressent donc go faire pareil que pour le nouveau "is_checked"
        int color = squares[coordonate] & COLOR_MASK;
        std::unordered_set<int> unsafe_squares = {};
        std::vector<int> movable_squares = {};
        std::vector<int> attacked_squares = {};
        int castle_rights = game_state.get_castle_rights();

        if ((white_to_play) && (color == WHITE) && (castle_rights & 0b1100 != 0)) {
            if (!is_attacked(white_king, color)) {
                bool white_queen_castle_possible = (squares[7] == WHITE | ROOK);
                if ()
                if ()
                for (int& piece : black_pieces) { // Cette boucle n'est vraiment pas opti, peut-être appliquer la fonction "is_checked" aux cases entre le roi et les tours ?
                    attacked_squares = get_movable_squares(piece);
                    unsafe_squares.insert(attacked_squares.begin(), attacked_squares.end());
                }
                if (castle_rights & 0b1000 != 0) { // White Queen Castle
                    bool white_queen_castle_possible = (squares[7] == WHITE | ROOK);
                    unsafe_squares.insert(white_pieces.begin(), white_pieces.end());
                    unsafe_squares.insert(black_pieces.begin(), black_pieces.end());
                    for (int& square : unsafe_squares) {
                        if ((square > coordonate) && (square < 8)) {
                            white_queen_castle_possible = false;
                            break;
                        }
                    }
                    if (white_queen_castle_possible) {
                        movable_squares.push_back(coordonate + 2);
                    }
                }
                if (castle_rights & 0b0100 != 0) { // White King Castle
                    bool white_king_castle_possible = (squares[0] == WHITE | ROOK);
                    unsafe_squares.insert(white_pieces.begin(), white_pieces.end());
                    unsafe_squares.insert(black_pieces.begin(), black_pieces.end());
                    for (int& square : unsafe_squares) {
                        if ((square < coordonate) && (square > 0)) {
                            white_king_castle_possible = false;
                            break;
                        }
                    }
                    if (white_king_castle_possible) {
                        movable_squares.push_back(coordonate + 2);
                    }
                }
            }
        }
        if ((!white_to_play) && (color == BLACK) && (castle_rights & 0b0011 != 0)) {
            if (!is_checked(color)) {
                for (int& piece : white_pieces) { // Cette boucle n'est vraiment pas opti, peut-être appliquer la fonction "is_checked" aux cases entre le roi et les tours ?
                    attacked_squares = get_movable_squares(piece);
                    unsafe_squares.insert(attacked_squares.begin(), attacked_squares.end());
                }
                if (castle_rights & 0b0010 != 0) { // Black Queen Castle
                    bool black_queen_castle_possible = (squares[63] == BLACK | ROOK);
                    unsafe_squares.insert(white_pieces.begin(), white_pieces.end());
                    unsafe_squares.insert(black_pieces.begin(), black_pieces.end());
                    for (int& square : unsafe_squares) {
                        if ((square > coordonate) && (square < 63)) {
                            black_queen_castle_possible = false;
                            break;
                        }
                    }
                    if (black_queen_castle_possible) {
                        movable_squares.push_back(coordonate + 2);
                    }
                }
                if (castle_rights & 0b0001 != 0) { // Black King Castle
                    bool black_king_castle_possible = (squares[0] == BLACK | ROOK);
                    unsafe_squares.insert(white_pieces.begin(), white_pieces.end());
                    unsafe_squares.insert(black_pieces.begin(), black_pieces.end());
                    for (int& square : unsafe_squares) {
                        if ((square < coordonate) && (square > 56)) {
                            black_king_castle_possible = false;
                            break;
                        }
                    }
                    if (black_king_castle_possible) {
                        movable_squares.push_back(coordonate + 2);
                    }
                }
            }
        }

        for (v : KING_VECTOR) {
            bool is_move_possible = true;
            if (coordonate + v < 0 || coordonate + v > 63) { // à vérifier
                is_move_possible = false;
            }
            if (abs(coordonate/8 - (coordonate + v)/8) > 1 || abs(coordonate % 8 - (coordonate + v) % 8) > 1) { // à vérifier
                is_move_possible = false;
            }
            if (is_move_possible) {
                if (get_piece_color(coordonate + v) != color) {
                    movables_squares.append(coordonate + v); // à vérifier
                }
            } 
        }
            
        /*
        if self.white_to_play and color == self.WHITE and self.game_state.get_castle_rights() & 0b1100 != 0:
            if not self.is_checked(color):
                for piece in self.black_pieces : attacked_squares += self.get_movables_squares(piece)
                unrockable_squares = list(set(attacked_squares + self.white_pieces + self.black_pieces))
                if self.game_state.get_castle_rights() & 0b1000 != 0: #White queen castle
                    white_queen_castle_possible = self.squares[7] == self.piece(self.WHITE, self.ROOK)
                    square = coordonate
                    while not square == 6 :
                        square += 1
                        if unrockable_squares.__contains__(square):
                            white_queen_castle_possible = False
                            break
                    if white_queen_castle_possible:
                        movables_squares.append(coordonate + 2)
                
                if self.game_state.get_castle_rights() & 0b0100 != 0: #White king castle
                    white_king_castle_possible = self.squares[0] == self.piece(self.WHITE, self.ROOK)
                    square = coordonate
                    while not square == 1 :
                        square -= 1
                        if unrockable_squares.__contains__(square):
                            white_king_castle_possible = False
                            break
                    if white_king_castle_possible:
                        movables_squares.append(coordonate - 2)

        elif not self.white_to_play and color == self.BLACK and self.game_state.get_castle_rights() & 0b0011 != 0:
            if not self.is_checked(color):
                for piece in self.white_pieces:
                    attacked_squares += self.get_movables_squares(piece)
                unrockable_squares = list(
                    set(attacked_squares + self.black_pieces + self.white_pieces))
                
                if self.game_state.get_castle_rights() & 0b0010 != 0:
                    black_queen_castle_possible = self.squares[63] == self.piece(self.BLACK, self.ROOK)
                    square = coordonate
                    while not square == 62 :
                        square += 1
                        if unrockable_squares.__contains__(square):
                            black_queen_castle_possible = False
                            break
                    if black_queen_castle_possible:
                        movables_squares.append(coordonate + 2)
                
                if self.game_state.get_castle_rights() & 0b0001 != 0:
                    black_king_castle_possible = self.squares[56] == self.piece(self.BLACK, self.ROOK)
                    square = coordonate
                    while not square == 57 :
                        square -= 1
                        if unrockable_squares.__contains__(square):
                            black_king_castle_possible = False
                            break
                    if black_king_castle_possible:
                        movables_squares.append(coordonate - 2)
                        
        for v in self.KING_VECTOR:
            is_move_possible = True
            if coordonate + v < 0 or coordonate + v > 63:
                is_move_possible = False
            if abs(coordonate//8 - (coordonate + v)//8) > 1 or abs(coordonate % 8 - (coordonate + v) % 8) > 1:
                is_move_possible = False
            if is_move_possible:
                if self.get_piece_color(coordonate + v) != color:
                    movables_squares.append(coordonate + v)

        return movables_squares
    
    */
    }

};