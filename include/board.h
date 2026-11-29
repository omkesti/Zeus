#pragma once

// built-in
#include <iostream>
#include <vector>

// defined
#include "types.h"

#include <iostream>
#include <string>

// Piece art: 3 lines, exactly 7 chars each.
// '#' is replaced with the piece letter (UPPERCASE = white, lowercase = black)
static const char* ART_PAWN[3] = { "       ",
                                     "   O   ",
                                     "  /#\\  " };

static const char* ART_KNIGHT[3] = { "  /\\_  ",
                                     " /#  \\ ",
                                     " /___| " };

static const char* ART_BISHOP[3] = { "   ^   ",
                                     "  (#)  ",
                                     "  /_\\  " };

static const char* ART_ROOK[3] = { "  ^^^  ",
                                     " |_#_| ",
                                     " /___\\ " };

static const char* ART_QUEEN[3] = { " \\ | / ",
                                     "  (#)  ",
                                     "  /_\\  " };

static const char* ART_KING[3] = { "  _+_  ",
                                     "  (#)  ",
                                     "  /_\\  " };

static const char* ART_EMPTY[3] = { "       ",
                                     "       ",
                                     "       " };

class CHESS_BOARD
{
    friend class SEARCH;
private:
    
    int BOARD[120] =
    {
        // 0 - 19
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,

        // Rank 8
        PIECES::OFF,
        PIECES::B_ROOK,PIECES::B_KNIGHT,PIECES::B_BISHOP,PIECES::B_QUEEN,
        PIECES::B_KING,PIECES::B_BISHOP,PIECES::B_KNIGHT,PIECES::B_ROOK,
        PIECES::OFF,

        // Rank 7
        PIECES::OFF,
        PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,
        PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,
        PIECES::OFF,

        // Rank 6
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 5
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 4
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 3
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 2
        PIECES::OFF,
        PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,
        PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,
        PIECES::OFF,

        // Rank 1
        PIECES::OFF,
        PIECES::W_ROOK,PIECES::W_KNIGHT,PIECES::W_BISHOP,PIECES::W_QUEEN,
        PIECES::W_KING,PIECES::W_BISHOP,PIECES::W_KNIGHT,PIECES::W_ROOK,
        PIECES::OFF,

        // 100 - 119
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF
    };

    BoardState              HISTORY[512];
    int                     HISTORY_TRACKER = -1;

    bool                    WHITE_TURN = true;

    HISTORY_BUNDLE          HISTORY_getter = { HISTORY, &HISTORY_TRACKER };

    bool                    VALID_CASTLE_BOOLS[4] = { true, true, true, true };
    unsigned int            CASTLING_RIGHTS : 4 = 0b1111;

    bool isWhite(const int POS)
    {
        if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
            return true;
        else return false;
    }
    
    char PIECE_MAP(int piece) {
        switch (piece)
        {
        case PIECES::EMPTY:    return '.';

        case PIECES::W_PAWN:   return 'P';
        case PIECES::W_KNIGHT: return 'N';
        case PIECES::W_BISHOP: return 'B';
        case PIECES::W_ROOK:   return 'R';
        case PIECES::W_QUEEN:  return 'Q';
        case PIECES::W_KING:   return 'K';

        case PIECES::B_PAWN:   return 'p';
        case PIECES::B_KNIGHT: return 'n';
        case PIECES::B_BISHOP: return 'b';
        case PIECES::B_ROOK:   return 'r';
        case PIECES::B_QUEEN:  return 'q';
        case PIECES::B_KING:   return 'k';

        default: return 'X';
        }
    }
    
    std::string PIECE_ART(int piece, int line) {
        const char** art = nullptr;

        switch (piece)
        {
        case PIECES::W_PAWN:   case PIECES::B_PAWN:   art = (const char**)ART_PAWN;   break;
        case PIECES::W_KNIGHT: case PIECES::B_KNIGHT: art = (const char**)ART_KNIGHT; break;
        case PIECES::W_BISHOP: case PIECES::B_BISHOP: art = (const char**)ART_BISHOP; break;
        case PIECES::W_ROOK:   case PIECES::B_ROOK:   art = (const char**)ART_ROOK;   break;
        case PIECES::W_QUEEN:  case PIECES::B_QUEEN:  art = (const char**)ART_QUEEN;  break;
        case PIECES::W_KING:   case PIECES::B_KING:   art = (const char**)ART_KING;   break;
        default:                                      art = (const char**)ART_EMPTY;  break;
        }

        std::string s = art[line];

        // Replace '#' with the colour-specific letter (reuses your PIECE_MAP)
        for (char& c : s)
            if (c == '#') c = PIECE_MAP(piece);

        return s;
    }

    void UPDATE_MOVE(int pos, int target)
    {
        // NEW LOGIC
        HISTORY_TRACKER++;

        // ------- Reset en-pessant tracker ------
        HISTORY[HISTORY_TRACKER].en_Pessant_SQUARE = -1;

        // ------- Adding move to History --------
        HISTORY[HISTORY_TRACKER].move = { BOARD[pos], pos, target };

        // ------- Adding captured entity --------
        HISTORY[HISTORY_TRACKER].PIECE_CAPTURED = BOARD[target];
        
        // ------- Adding Castling Rights --------
        HISTORY[HISTORY_TRACKER].CASTLING_RIGHTS = CASTLING_RIGHTS;
        CASTLING_RIGHT_CHECK(pos, target);

        // ------- Adding/Playing EnPessant if done ------
        if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_PAWN : PIECES::B_PAWN))
        {
            if ((BOARD[target] == PIECES::EMPTY) &&
                (((WHITE_TURN) ? (pos - target) : (target - pos) ) == 11 ||
                    ((WHITE_TURN) ? (pos - target) : (target - pos) ) == 9))
            {
                HISTORY[HISTORY_TRACKER].en_Pessant_SQUARE = ((WHITE_TURN) ? (target + 10) : (target - 10));
                BOARD[(WHITE_TURN) ? (target + 10) : (target - 10)] = PIECES::EMPTY;
            }
        }

        // If there is a castling move
        if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            if (target - pos == 2) {
                BOARD[target - 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[target + 1] = PIECES::EMPTY;
            }
            else if (pos - target == 2) {
                BOARD[target + 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[target - 2] = PIECES::EMPTY;
            }
        }

        // Moving Regular Pieces
        BOARD[target] = BOARD[pos];
        BOARD[pos] = PIECES::EMPTY;

        // ------ TURN switching -------
        WHITE_TURN = !WHITE_TURN;
    }

    void CASTLING_RIGHT_CHECK(const int pos, const int target)
    {
        CASTLING_RIGHTS &= CASTLING_MASKS[pos];
        CASTLING_RIGHTS &= CASTLING_MASKS[target];
    }
    
    void INVALID()
    {
        std::cout << "\nInvalid Move Played.\n";
    }

    void clearScreen() {
        // \033[H moves the cursor to the top-left corner
        // \033[2J clears the entire screen
        // \033[3J clears the scrollback buffer (optional)
        std::cout << "\033[H\033[2J\033[3J" << std::flush;
    }

public:

    int* GET_BOARD() 
    {
        return BOARD;
    }
    
    void SHOW_BOARD() {
        //clearScreen();

        const std::string border = "    +-------+-------+-------+-------+-------+-------+-------+-------+\n";

        std::cout << border;

        for (int rank = 2; rank <= 9; rank++)
        {
            for (int line = 0; line < 3; line++)
            {
                // Rank label on the middle line only
                if (line == 1) std::cout << "  " << (10 - rank) << " ";
                else           std::cout << "    ";

                for (int file = 1; file <= 8; file++)
                {
                    int sq = rank * 10 + file;
                    std::cout << '|' << PIECE_ART(BOARD[sq], line);
                }
                std::cout << "|\n";
            }
            std::cout << border;
        }

        //std::cout << "\n";
        std::cout << "       a       b       c       d       e       f       g       h\n";
    }

    void SHOW_HISTORY()
    {
        std::cout << "\n---- Move Log ----";
        std::cout << "\nPiece - From - To\n";

        for (int i = 0; i <= HISTORY_TRACKER; i++)
        {
            std::cout << HISTORY[i].move.piece << "  |  " <<
                HISTORY[i].move.pos << "  |  " <<
                HISTORY[i].move.target << std::endl;
        }
    }

    bool MAKE_MOVE(Move move)
    {
        if ((BOARD[move.pos] != PIECES::EMPTY && BOARD[move.pos] != PIECES::OFF) &&
            (BOARD[move.target] != PIECES::OFF || ((WHITE_TURN) ? !isWhite(move.target) : isWhite(move.target))))
        {           
            UPDATE_MOVE(move.pos, move.target);
            return true;
        }
        else
        {
            INVALID();
            return false;
        }
    }

    bool UNMAKE_MOVE()
    {
        // NEW LOGIC
        
        // -------- 
        WHITE_TURN = !WHITE_TURN;
        if (HISTORY_TRACKER == -1) return false;

        BoardState STATE = HISTORY[HISTORY_TRACKER--];
        Move move = STATE.move;
        
        // ---------- Updating physically on BOARD ---------

        // Updating MAIN Pieces
        BOARD[move.target] = STATE.PIECE_CAPTURED;
        BOARD[move.pos] = move.piece;
        
        // Updating Rook if there was a castling move
        if (move.piece == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            if (move.target - move.pos == 2) {
                BOARD[move.target + 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target - 1] = PIECES::EMPTY;
            }
            else if (move.pos - move.target == 2) {
                BOARD[move.target - 2] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target + 1] = PIECES::EMPTY;
            }
        }

        // En-Pessant Updating
        if (STATE.en_Pessant_SQUARE != -1)
        {
            BOARD[(WHITE_TURN) ? (move.target + 10) : (move.target - 10)] = ((WHITE_TURN) ? PIECES::B_PAWN : PIECES::W_PAWN);
        }
        
        // Restoring Castling Rights
        CASTLING_RIGHTS = STATE.CASTLING_RIGHTS;

        return true;
    }

    void SHOW_CAPTURED_MOVE()
    {
        std::cout << "\n ----------- Captured Piece Log -----------\n";

        for (int i = 0; i <= HISTORY_TRACKER; i++) {
            if (HISTORY[i].PIECE_CAPTURED != 0 && HISTORY[i].PIECE_CAPTURED != -1) {
                std::cout << HISTORY[i].PIECE_CAPTURED << "    |    " << HISTORY_TRACKER << std::endl;
            }
        }
    }

    bool GET_TURN()
    {
        return WHITE_TURN;
    }
    
    const bool* GET_CASTLE_BOOLS()
    {
        return VALID_CASTLE_BOOLS;
    }

    HISTORY_BUNDLE* GET_HISTORY()
    {
        return &HISTORY_getter;
    }

    void RESET_BOARD()
    {
        while (HISTORY_TRACKER != -1) { UNMAKE_MOVE(); }
    }
};
