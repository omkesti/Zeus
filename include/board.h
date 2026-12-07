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

    int WKING_POS = 95;
    int BKING_POS = 25;

    bool isWhite(const int POS);
    char PIECE_MAP(int piece);
    
    std::string PIECE_ART(int piece, int line);

    void UPDATE_MOVE(int pos, int target, char PROM = '\0');

    void CASTLING_RIGHT_CHECK(const int pos, const int target);
    
    void INVALID();

public:

    void clearScreen();

    int* GET_BOARD();
    
    void SHOW_BOARD();

    void SHOW_HISTORY();

    bool MAKE_MOVE(Move move);

    bool UNMAKE_MOVE();

    void SHOW_CAPTURED_MOVE();

    bool GET_TURN();
    
    const bool* GET_CASTLE_BOOLS();

    HISTORY_BUNDLE* GET_HISTORY();

    void RESET_BOARD();

    std::string mailboxToSquare(int mailboxIndex);

    int squareToMailbox(const std::string& square);

    std::string pieceToString(int piece);

    int findKing(bool isTurnWhite);

    int getWhiteKingPOS();

    int getBlackKingPOS();

};
