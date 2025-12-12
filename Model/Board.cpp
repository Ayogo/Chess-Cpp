#include <array>
#include <vector>
#include <unordered_set>

#include "Constants.cpp"
#include "Game_state.cpp"
#include "Zobrist.cpp"
#include "Move.cpp"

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
    std::vector<int> zobrist_key_history;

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

    bool is_attacked(int square, int defending_color) { // à modifier (vérifier au travers des bitboards)
        std::vector<int> attacking_pieces;
        if (defending_color == WHITE) {attacking_pieces = black_pieces;}
        else {attacking_pieces = white_pieces;}

        int column = square % 8;
        int row = square / 8;

        for (vector : ROOK_VECTOR) { // Vérification des attaques par les tours et les reines
            while (true) {
                int next_square = square + vector;
                if (next_square < 0 || next_square > 63) {break;}
                if ((next_square / 8 != row) && (next_square % 8 != column)) {break;}
                int piece = squares[next_square];
                if (piece == EMPTY) {continue;}
                if (piece && COLOR_MASK == defending_color) {break;}
                if (piece && PIECE_MASK == ROOK) {return true;} // Ces deux instruction pourraient être réunies en une seul avec un format de bitboard spécial
                if (piece && PIECE_MASK == QUEEN) {return true;}
            }
        }
        for (vector : BISHOP_VECTOR) { // Vérification des attaques par les fous et les reines
            while (true) {
                int next_square = square + vector;
                if (next_square < 0 || next_square > 63) {break;}
                if ((next_square / 8 == row) || (next_square % 8 == column)) {break;}
                int piece = squares[next_square];
                if (piece == EMPTY) {continue;}
                if (piece && COLOR_MASK == defending_color) {break;}
                if (piece && PIECE_MASK == BISHOP) {return true;} // Ces deux instruction pourraient être réunies en une seul avec un format de bitboard spécial
                if (piece && PIECE_MASK == QUEEN) {return true;}
            }
        }

        for (vector : KNIGHT_VECTOR) { // Vérification des attaques par les cavaliers
            int next_square = square + vector;
            if (next_square < 0 || next_square > 63) {continue;}
            if (abs((next_square / 8) - row) > 2 || abs((next_square % 8) - column) > 2) {continue;}
            int piece = squares[next_square];
            if (piece == EMPTY) {continue;}
            if (piece && COLOR_MASK == defending_color) {continue;}
            if (piece && PIECE_MASK == KNIGHT) {return true;}
        }

        // Vérification des attaques par les pions et le roi adverses
        if (defending_color == WHITE) {
            for (int attack_square : {square - 7, square - 9}) {
                if (attack_square < 0 || attack_square > 63) {continue;}
                if (abs((attack_square / 8) - row) != 1 || abs((attack_square % 8) - column) != 1) {continue;}
                if(squares[attack_square] == BLACK | PAWN) {return true;}
                if(max(abs(black_king / 8 - row), abs(black_king % 8 - column)) <2) {return true;} 
            }
        } else {
            for (int attack_square : {square + 7, square + 9}) {
                if (attack_square < 0 || attack_square > 63) {continue;}
                if (abs((attack_square / 8) - row) != 1 || abs((attack_square % 8) - column) != 1) {continue;}
                if(squares[attack_square] == WHITE | PAWN) {return true;}
                if(max(abs(white_king / 8 - row), abs(white_king % 8 - column)) <2) {return true;}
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
        int color = squares[coordonate] & COLOR_MASK;
        std::vector<int> movable_squares = {};
        int castle_rights = game_state.get_castle_rights();

        if ((white_to_play) && (color == WHITE) && ((castle_rights & 0b1100) != 0)) {
            if (!is_attacked(3, WHITE)) {
                if ((squares[7] == (WHITE | ROOK)) && (castle_rights & 0b1000) != 0) { // White Queen Castle
                    if (squares[6] == EMPTY && squares[5] == EMPTY && squares[4] == EMPTY) {
                        if (!is_attacked(5, WHITE) && !is_attacked(4, WHITE)) {
                            movable_squares.push_back(5); // Add queen-side castling move
                        }
                    }
                }

                if ((squares[0] == (WHITE | ROOK)) && (castle_rights & 0b0100) != 0) { // White King Castle
                    if (squares[1] == EMPTY && squares[2] == EMPTY) {
                        if (!is_attacked(1, WHITE) && !is_attacked(2, WHITE)) {
                            movable_squares.push_back(1); // Add king-side castling move
                        }
                    }
                }
            }
        }
        if ((!white_to_play) && (color == BLACK) && ((castle_rights & 0b0011) != 0)) {
            if (!is_attacked(59, BLACK)) {
                if ((squares[63] == (BLACK | ROOK)) && (castle_rights & 0b0010) != 0) { // Black Queen Castle
                    if (squares[62] == EMPTY && squares[61] == EMPTY && squares[60] == EMPTY) {
                        if (!is_attacked(61, BLACK) && !is_attacked(60, BLACK)) {
                            movable_squares.push_back(61); // Add queen-side castling move
                        }
                    }
                }

                if ((squares[56] == (BLACK | ROOK)) && (castle_rights & 0b0001) != 0) { // Black King Castle
                    if (squares[57] == EMPTY && squares[58] == EMPTY) {
                        if (!is_attacked(57, BLACK) && !is_attacked(58, BLACK)) {
                            movable_squares.push_back(57); // Add king-side castling move
                        }
                    }
                }
            }
        }
        for (int v : KING_VECTOR) {
            if (coordonate + v < 0 || coordonate + v > 63) {continue;}
            if (abs(coordonate/8 - (coordonate + v)/8) > 1 || abs(coordonate % 8 - (coordonate + v) % 8) > 1) {continue;}
            if (get_piece_color(coordonate + v) == color) {continue;}
            if (!is_attacked(coordonate + v, color)) {
                movable_squares.push_back(coordonate + v);
            }
        }
        return movable_squares;
    }

    vector<int> get_knight_movable_squares (int coordonate) {
        int color = squares[coordonate] & COLOR_MASK;
        std::vector<int> movable_squares = {};
        for (int v : KNIGHT_VECTOR) {
            if (coordonate + v < 0 || coordonate + v > 63) {continue;}
            if (abs(coordonate/8 - (coordonate + v)/8) > 2 || abs(coordonate % 8 - (coordonate + v) % 8) > 2) {continue;}
            if (get_piece_color(coordonate + v) != color) {
                movable_squares.push_back(coordonate + v);
            }
        }
        return movable_squares;
    }

    vector<int> get_rook_movable_squares (int coordonate) {
        int color = squares[coordonate] & COLOR_MASK;
        std::vector<int> movable_squares = {};
        for (int vector : ROOK_VECTOR) {
            int next_square = coordonate;
            while (true) {
                next_square += vector;
                if (next_square < 0 || next_square > 63) {break;}
                // Break if the move wraps around the board horizontally
                if ((vector == 1 || vector == -1) && (next_square / 8 != coordonate / 8)) {break;} // horizontal wrap
                int piece = squares[next_square]; 
                if (piece == EMPTY) {
                    movable_squares.push_back(next_square);
                    continue;
                }
                if ((piece & COLOR_MASK) == color) {break;}
                movable_squares.push_back(next_square);
                break;
            }
        }
        return movable_squares;
    }
        
    vector<int> get_bishop_movable_squares (int coordonate) {
        int color = squares[coordonate] & COLOR_MASK;
        std::vector<int> movable_squares = {};
        for (int vector : BISHOP_VECTOR) {
            int next_square = coordonate;
            while (true) {
                next_square += vector;
                if (next_square < 0 || next_square > 63) {break;}
                // Break if the move wraps around the board horizontally
                if ((vector == 7 || vector == -9) && (next_square % 8 == 7)) {break;} // left diagonal wrap
                if ((vector == 9 || vector == -7) && (next_square % 8 == 0)) {break;} // right diagonal wrap
                int piece = squares[next_square]; 
                if (piece == EMPTY) {
                    movable_squares.push_back(next_square);
                    continue;
                }
                if ((piece & COLOR_MASK) == color) {break;}
                movable_squares.push_back(next_square);
                break;
            }
        }
        return movable_squares;
    }
    
    vector<int> get_queen_movable_squares (int coordonate) {
        std::vector<int> rook_moves = get_rook_movable_squares(coordonate);
        std::vector<int> bishop_moves = get_bishop_movable_squares(coordonate);
        rook_moves.insert(rook_moves.end(), bishop_moves.begin(), bishop_moves.end());
        return rook_moves;
    }

    vector<int> get_pawn_movable_squares (int coordonate) {
        int color = squares[coordonate] & COLOR_MASK;
        std::vector<int> movable_squares = {};
        int direction = (color == WHITE) ? 8 : -8;
        int start_row = (color == WHITE) ? 1 : 6;
        int en_passant_file = game_state.get_en_passant_file();

        // Forward move
        if (squares[coordonate + direction] == EMPTY) {
            movable_squares.push_back(coordonate + direction);
            // Double move from starting position
            if ((coordonate / 8) == ((color == WHITE) ? 1 : 6) && squares[coordonate + 2 * direction] == EMPTY) {
                movable_squares.push_back(coordonate + 2 * direction);
            }
        }

        // Captures
        for (int capture_offset : {direction - 1, direction + 1}) {
            int target_square = coordonate + capture_offset;
            if (target_square < 0 || target_square > 63) {continue;}
            if (abs((target_square % 8) - (coordonate % 8)) != 1) {continue;} // Ensure no wrap-around
            int target_piece = squares[target_square];
            if (target_piece != EMPTY && (target_piece & COLOR_MASK) != color) {
                movable_squares.push_back(target_square);
                continue;
            }
            // En passant
            if ((target_square / 8 == ((color == WHITE) ? 5 : 2)) && (target_square % 8 == en_passant_file)) {
                movable_squares.push_back(target_square);
            }
        }

        return movable_squares;
    }

    vector<int> get_allowed_squares (int coordonate) {
        int color = squares[coordonate] & COLOR_MASK;
        int piece_type = squares[coordonate] & PIECE_MASK;
        std::vector<int> movable_squares = get_movable_squares(coordonate);
        std::vector<int> allowed_squares = {};
        for (int target_square : movable_squares) {
            // Simulate the move
            int captured_piece = squares[target_square];
            squares[target_square] = squares[coordonate];
            squares[coordonate] = EMPTY;
            bool is_en_passant = false;

            // Find king's position, handle castling and en passant
            if (piece_type == KING) {
                int king_square = target_square;
                if (abs(coordonate - target_square) == 2) {
                    // Castling move
                    switch (target_square)
                    {
                    case 1: // White king-side
                        squares[2] = EMPTY; squares[0] = WHITE | ROOK; break;
                    case 5: // White queen-side
                        squares[4] = EMPTY; squares[7] = WHITE | ROOK; break;
                    case 57: // Black king-side
                        squares[58] = EMPTY; squares[56] = BLACK | ROOK; break;
                    case 61: // Black queen-side
                        squares[60] = EMPTY; squares[63] = BLACK | ROOK; break;
                    }
                }
            }
            else {
                int king_square = (color == WHITE) ? white_king : black_king;
                if (is_en_passant_available() && piece_type == PAWN) {
                    if (target_square % 8 != coordonate % 8 && captured_piece == EMPTY) {
                        // Handle en passant capture
                        int pawn_square = target_square + ((color == WHITE) ? -8 : 8);
                        captured_piece = squares[pawn_square];
                        squares[pawn_square] = EMPTY;
                        is_en_passant = true;
                    }
                }
            }

            // Check if king is in check
            if (!is_attacked(king_square, color)) {
                allowed_squares.push_back(target_square);
            }

            // Undo the move
            squares[coordonate] = squares[target_square];
            squares[target_square] = captured_piece;
            if (is_en_passant) {
                int pawn_square = target_square + ((color == WHITE) ? -8 : 8);
                squares[pawn_square] = captured_piece;
            }
        }

    return allowed_squares;
    }

    bool is_pat () {
        for (int piece_square : get_colored_pieces(white_to_play ? WHITE : BLACK)) {
            if (get_allowed_squares(piece_square).size() > 0) {return false;}
        }
        return true;
    }
    
    void move (Move move) {
        game_state_history.push_back(game_state.get_game_state());
        zobrist_key_history.push_back(zobrist.get_zobrist_key());

        int start = move.get_start();
        int end = move.get_end();
        int flag = move.get_flag();

        // Castle
        if (start == white_king) {
            if (game_state.get_white_castle_rights() != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_white_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }

            if (end == 1) { // White king-side
                squares[2] = WHITE | ROOK;
                whites_pieces.push_back(2);
                zobrist.update_zobrist_key(2, WHITE | ROOK);

                squares[0] = WHITE | ROOK;
                whites_pieces.remove(whites_pieces.find(0));
                zobrist.update_zobrist_key(0, WHITE | ROOK);
            } else if (end == 5) { // White queen-side
                squares[4] = WHITE | ROOK;
                whites_pieces.push_back(4);
                zobrist.update_zobrist_key(4, WHITE | ROOK);

                squares[7] = WHITE | ROOK;
                whites_pieces.remove(whites_pieces.find(7));
                zobrist.update_zobrist_key(7, WHITE | ROOK);
            }
            white_king = end;
        } else if (start == black_king) {
            if (game_state.get_black_castle_rights() != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_black_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }

            if (end == 61) { // Black queen-side
                squares[60] = WHITE | ROOK;
                whites_pieces.push_back(60);
                zobrist.update_zobrist_key(60, WHITE | ROOK);

                squares[63] = WHITE | ROOK;
                whites_pieces.remove(whites_pieces.find(63));
                zobrist.update_zobrist_key(63, WHITE | ROOK);
            } else if (end == 57) { // Black king-side
                squares[58] = WHITE | ROOK;
                whites_pieces.push_back(58);
                zobrist.update_zobrist_key(58, WHITE | ROOK);

                squares[56] = WHITE | ROOK;
                whites_pieces.remove(whites_pieces.find(56));
                zobrist.update_zobrist_key(56, WHITE | ROOK);
            }
            black_king = end;
        } else if (start == 7 || end == 7) {
            if (game_state.get_white_castle_rights() & 0b1000 != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_white_queen_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }
        } else if (start == 0 || end == 0) {
            if (game_state.get_white_castle_rights() & 0b0100 != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_white_king_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }
        } else if (start == 63 || end == 63) {
            if (game_state.get_black_castle_rights() & 0b0010 != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_black_queen_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }
        } else if (start == 56 || end == 56) {
            if (game_state.get_black_castle_rights() & 0b0001 != 0) {
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
                game_state.clear_black_king_castle();
                zobrist.zobrist_key ^= zobrist.CASTLE_STATE[game_state.get_castle_rights()];
            }
        }

        // TAKE
        if (squares[end] != EMPTY) {
            game_state.reset_time_since_last_taken();
            int taken_piece = squares[end];
            game_state.set_piece_taken_type(taken_piece & PIECE_MASK);
            zobrist.update_zobrist_key(end, taken_piece);
            if (taken_piece & COLOR_MASK == WHITE) {
                white_pieces.remove(white_pieces.find(end));
            } else {
                black_pieces.remove(black_pieces.find(end));
            }
            zobrist.update_zobrist_key(end, taken_piece);
        } else {
            game_state.increment_time_since_last_taken();
            game_state.set_piece_taken_type(EMPTY);
        }

        // MOVE
        squares[end] = squares[start];
        zobrist.update_zobrist_key(end, squares[end]);
        zobrist.update_zobrist_key(start, squares[start]);
        if (whites_to_play) {
            white_pieces.remove(white_pieces.find(start));
            white_pieces.push_back(end);
        } else {
            black_pieces.remove(black_pieces.find(start));
            black_pieces.push_back(end);
        }

        // PROMOTION
        int promoted_piece_type = move.get_promoted_piece_type();
        if (promoted_piece_type != EMPTY) {
            int color = squares[end] & COLOR_MASK;
            squares[end] = color | promoted_piece_type;
            zobrist.update_zobrist_key(end, color | PAWN);
            zobrist.update_zobrist_key(end, squares[end]);
        }

        // EN PASSANT
        else if (flag == FLAG_EnPassantCapture) {
            int pawn_square = end + ((squares[end] & COLOR_MASK) == WHITE ? -8 : 8);
            int captured_piece = squares[pawn_square]; 
            squares[pawn_square] = EMPTY;
            zobrist.update_zobrist_key(pawn_square, captured_piece);
            if (captured_piece & COLOR_MASK == WHITE) {
                white_pieces.remove(white_pieces.find(pawn_square));
            } else {
                black_pieces.remove(black_pieces.find(pawn_square));
            }
        }

        // DOUBLE PAWN PUSH
        if (flag == FLAG_DoublePawnPush) {
            if (!game_state.is_en_passant_available()) {
                game_state.set_en_passant_available(true);
                zobrist.update_zobrist_key_en_passant_availability();
            }
            zobrist.update_zobrist_key_en_passant_file(game_state.get_en_passant_file());
            game_state.set_en_passant_file(coordonate % 8);
            zobrist.update_zobrist_key_en_passant_file(coordonate % 8);
        } else if (game_state.is_en_passant_available()) {
            game_state.set_en_passant_available(false);
            zobrist.update_zobrist_key_en_passant_availability();
            zobrist.update_zobrist_key_en_passant_file(game_state.get_en_passant_file());
            game_state.set_en_passant_file(0b000);
            zobrist.update_zobrist_key_en_passant_file(0b000);
        }

        ++turn_number;
        white_to_play = !white_to_play;
        zobrist.update_zobrist_key_side_to_play();
        move_history.push_back(move.get_move_int());
    }

    void undo_move () {
        Move move(move_history.back());
        move_history.pop_back();
        int move_color = white_to_play ? BLACK : WHITE;

        int start = move.get_start();
        int end = move.get_end();

        // UNMOVE
        squares[start] = squares[end];
        if (move_color == WHITE) {
            white_pieces.remove(white_pieces.find(end));
            white_pieces.push_back(start);
            if (end == white_king) {white_king = start;}
            if (game_state.get_piece_taken_type() != EMPTY) {
                squares[end] = piece(BLACK, game_state.get_piece_taken_type());
                black_pieces.push_back(end);
            } else {
                squares[end] = EMPTY;
            }
        } else {
            black_pieces.remove(black_pieces.find(end));
            black_pieces.push_back(start);
            if (end == black_king) {black_king = start;}
            if (game_state.get_piece_taken_type() != EMPTY) {
                squares[end] = piece(WHITE, game_state.get_piece_taken_type());
                white_pieces.push_back(end);
            } else {
                squares[end] = EMPTY;
            }
        }

        // PROMOTION
        if (move.is_promote()) {
            squares[start] = piece(move_color, PAWN);
        }

        // EN PASSANT
        else if (move.is_en_passant()) {
            if (move_color == WHITE) {
                squares[end + 8] = piece(BLACK, PAWN);
                black_pieces.push_back(end + 8);
            } else {
                squares[end - 8] = piece(WHITE, PAWN);
                white_pieces.push_back(end - 8);
            }
        }

        else if (move.is_castling()) {
            if (start == white_king) {
                if (end == 1) { // White king-side
                    squares[0] = WHITE | ROOK;
                    white_pieces.push_back(0);
                    squares[2] = EMPTY;
                    white_pieces.remove(white_pieces.find(2));
                } else { // White queen-side
                    squares[7] = WHITE | ROOK;
                    white_pieces.push_back(7);
                    squares[4] = EMPTY;
                    white_pieces.remove(white_pieces.find(4));
                }
            } else {
                if (end == 61) { // Black queen-side
                    squares[63] = BLACK | ROOK;
                    black_pieces.push_back(63);
                    squares[60] = EMPTY;
                    black_pieces.remove(black_pieces.find(60));
                } else { // Black king-side
                    squares[56] = BLACK | ROOK;
                    black_pieces.push_back(56);
                    squares[58] = EMPTY;
                    black_pieces.remove(black_pieces.find(58));
                }
            }
        }

        game_state.set_game_state(game_state_history.back());
        game_state_history.pop_back();
        zobrist.set_zobrist_key(zobrist_key_history.back());
        zobrist_key_history.pop_back();
        white_to_play = !white_to_play;
        --turn_number;
    }

    Move create_move (int start, int end, int promoted_piece_type = EMPTY) {
        if (squares[start] & PIECE_MASK == KING) {
            if (abs(start - end) == 2) {
                return Move(start, end, FLAG_Castling);
            }
        } else if (squares[start] & PIECE_MASK == PAWN) {
            if (end % 8 != start % 8 && squares[end] == EMPTY) {
                return Move(start, end, FLAG_EnPassantCapture);
            } else if (abs(end - start) == 16) {
                return Move(start, end, FLAG_None);
            } else if ((end / 8 == 0 || end / 8 == 7)) {
                switch (promoted_piece_type)
                {
                case QUEEN: return Move(start, end, FLAG_PromoteToQueen);
                case ROOK: return Move(start, end, FLAG_PromoteToRook);
                case BISHOP: return Move(start, end, FLAG_PromoteToBishop);
                case KNIGHT: return Move(start, end, FLAG_PromoteToKnight);
                default: break;
                }
            }
        }
        return Move(start, end);
    }

    void set_from_fen (std::string fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1") {
        int FEN_iterator = 0;
        int square = 63;

        char FEN_caracter = 0;
        while (square >= 0) {
            FEN_caracter = fen[FEN_iterator];
            for (char c : PIECES_TYPE_STR) {
                if (FEN_caracter == c) {
                    switch (c) {
                        case 'K': squares[square] = WHITE | KING; white_king = square; white_pieces.push_back(square); break;
                        case 'Q': squares[square] = WHITE | QUEEN; white_pieces.push_back(square); break;
                        case 'R': squares[square] = WHITE | ROOK; white_pieces.push_back(square); break;
                        case 'B': squares[square] = WHITE | BISHOP; white_pieces.push_back(square); break;
                        case 'N': squares[square] = WHITE | KNIGHT; white_pieces.push_back(square); break;
                        case 'P': squares[square] = WHITE | PAWN; white_pieces.push_back(square); break;
                        case 'k': squares[square] = BLACK | KING; black_king = square; black_pieces.push_back(square); break;
                        case 'q': squares[square] = BLACK | QUEEN; black_pieces.push_back(square); break;
                        case 'r': squares[square] = BLACK | ROOK; black_pieces.push_back(square); break;
                        case 'b': squares[square] = BLACK | BISHOP; black_pieces.push_back(square); break;
                        case 'n': squares[square] = BLACK | KNIGHT; black_pieces.push_back(square); break;
                        case 'p': squares[square] = BLACK | PAWN; black_pieces.push_back(square); break;
                    }
                    --square;
                    break;
                }
            if (isdigit(FEN_caracter)) {square -= (FEN_caracter - '0');}
            ++FEN_iterator;
            }
        }
        ++FEN_iterator;
        if (fen[FEN_iterator] == 'w') {white_to_play = true;} else {white_to_play = false;}
        ++FEN_iterator;
        ++FEN_iterator;

        // Castling rights
        game_state.set_castle_rights(0b0000);
        while (fen[FEN_iterator] != ' ') {
            switch (fen[FEN_iterator]) {
                case 'K': game_state.set_white_king_castle(); break;
                case 'Q': game_state.set_white_queen_castle(); break;
                case 'k': game_state.set_black_king_castle(); break;
                case 'q': game_state.set_black_queen_castle(); break;
                case '-': break;
            }
            ++FEN_iterator;
        }
        
    }
};