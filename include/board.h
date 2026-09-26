#pragma once

// built-in
#include <iostream>
#include <vector>

// defined
#include "types.h"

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

    Move        MOVE_LOG[512];
    int         MOVES_TRACKER = -1;

    CAPTURED_MATERIAL_LOG CAP_PIECE_LOG[64];
    int CAP_PIECE_TRACKER = -1;

    Move_log    Move_log_getter = { MOVE_LOG, &MOVES_TRACKER };

    bool        WHITE_TURN = true;

    bool        whiteking_side = true;
    bool        whitequeen_side = true;
    bool        blackking_side = true;
    bool        blackqueen_side = true;

    bool        VALID_CASTLE_BOOLS[4] = { whiteking_side, whitequeen_side, blackking_side, blackqueen_side };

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

    void UPDATE_MOVE(int pos, int target)
    {
        // ------ Adding move to the Move log -------
        MOVE_LOG[++MOVES_TRACKER] = { BOARD[pos], pos, target };
        
        // ------ Push it to Captured Move log, if a piece is captured.
        if (BOARD[target] != PIECES::EMPTY)
        {
            CAP_PIECE_LOG[++CAP_PIECE_TRACKER] = { BOARD[target], MOVES_TRACKER };
        }

        // ------ Moving Piece physically on the Board -------
        BOARD[target] = BOARD[pos];
        BOARD[pos] = PIECES::EMPTY;

        // ------ TURN switching -------
        WHITE_TURN = !WHITE_TURN;
    }

    void CASTLING_MOVE_UPDATE(int pos)
    {
        if ((!whiteking_side || !whitequeen_side) &&
            BOARD[pos] == PIECES::W_KING)
        {
            whiteking_side = false;
            whitequeen_side = false;
        }
        else if ((!blackking_side || !blackqueen_side) &&
            BOARD[pos] == PIECES::B_KING)
        {
            blackking_side = false;
            blackqueen_side = false;
        }
        else if (!whiteking_side && pos == POS::H1)
            whiteking_side = false;
        else if (!blackking_side && pos == POS::H8)
            blackking_side = false;
        else if (!whitequeen_side && pos == POS::A1)
            whitequeen_side = false;
        else if (!blackqueen_side && pos == POS::A8)
            blackqueen_side = false;
    }

    void INVALID()
    {
        std::cout << "\nInvalid Move Played.\n";
    }

public:

    const int* GET_BOARD() 
    {
        return BOARD;
    }
    
    void SHOW_BOARD() {
        std::cout << "  +-----------------+\n";

        for (int rank = 2; rank <= 9; rank++)
        {
            std::cout << 10 - rank << " | ";

            for (int file = 1; file <= 8; file++)
            {
                int sq = rank * 10 + file;
                std::cout << PIECE_MAP(BOARD[sq]) << ' ';
            }

            std::cout << "| " << '\n';
        }

        std::cout << "  +-----------------+\n";
        std::cout << "    a b c d e f g h\n";
    }

    void SHOW_MOVE_LOG()
    {
        std::cout << "\n---- Move Log ----";
        std::cout << "\nPiece - From - To\n";

        for (int i = 0; i <= MOVES_TRACKER; i++)
        {
            std::cout << MOVE_LOG[i].piece << "  |  " <<
                MOVE_LOG[i].pos << "  |  " <<
                MOVE_LOG[i].target << std::endl;
        }
    }

    bool MAKE_MOVE(Move move)
    {
        if (((WHITE_TURN) ? isWhite(move.pos) : !isWhite(move.pos)) &&
            (BOARD[move.pos] != PIECES::EMPTY && BOARD[move.pos] != PIECES::OFF) &&
            (BOARD[move.target] != PIECES::OFF || ((WHITE_TURN) ? !isWhite(move.target) : isWhite(move.target))))
        {           
            CASTLING_MOVE_UPDATE(move.pos);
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
        if (MOVES_TRACKER == -1) return false;

        Move move = MOVE_LOG[MOVES_TRACKER];

        // ---------- Updating physically on BOARD ---------
        
        // Check if a Piece was captured on this move
        if (CAP_PIECE_LOG[CAP_PIECE_TRACKER].MOVE_NUM == MOVES_TRACKER) {
            BOARD[move.target] = CAP_PIECE_LOG[CAP_PIECE_TRACKER--].PIECE;
        }
        else {
            BOARD[move.target] = PIECES::EMPTY;
        }
        // Returning the Piece to where it was...
        BOARD[move.pos] = move.piece;

        // ---------- Decrement the MOVES Tracker ------------
        MOVES_TRACKER--;
    }

    bool GET_TURN()
    {
        return WHITE_TURN;
    }
    
    const bool* GET_CASTLE_BOOLS()
    {
        return VALID_CASTLE_BOOLS;
    }

    Move_log* GET_MOVE_LOG()
    {
        return &Move_log_getter;
    }
};
