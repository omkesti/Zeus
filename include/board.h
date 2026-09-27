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

    BoardState              HISTORY[512];
    int                     HISTORY_TRACKER = -1;

    CAPTURED_MATERIAL_LOG   CAP_PIECE_LOG[64];
    int                     CAP_PIECE_TRACKER = -1;

    CASTLING_BOOLS_LOG      CAST_BOOL_LOG[16];
    int                     CAST_BOOL_TRACKER = -1;

    bool                    WHITE_TURN = true;

    HISTORY_BUNDLE          HISTORY_getter = { HISTORY, &HISTORY_TRACKER };

    // whiteking_side | whitequeen_side | blackking_side | blackqueen_side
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

    void UPDATE_MOVE(int pos, int target)
    {
        // ------ Adding move to the Move log -------
        HISTORY[++HISTORY_TRACKER].move = { BOARD[pos], pos, target };
        
        // ------ Push it to Captured Move log, if a piece is captured.
        if (BOARD[target] != PIECES::EMPTY)
        {
            CAP_PIECE_LOG[++CAP_PIECE_TRACKER] = { BOARD[target], HISTORY_TRACKER, target };
        }

        // ------ Moving Piece physically on the Board -------
         
        // If there is an enPessant
        if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_PAWN : PIECES::B_PAWN))
        {
            if ((BOARD[target] == PIECES::EMPTY) && 
                (((WHITE_TURN) ? (pos - target) : (target - pos)) == 11 || 
                 ((WHITE_TURN) ? (pos - target) : (target - pos)) == 9))
            {
                CAP_PIECE_LOG[++CAP_PIECE_TRACKER] = { BOARD[(WHITE_TURN) ? (target + 10) : (target - 10)], HISTORY_TRACKER, ((WHITE_TURN) ? (target + 10) : (target - 10)) };
                BOARD[(WHITE_TURN) ? (target + 10) : (target - 10)] = PIECES::EMPTY;
            }
        }
        
        // If there is a castling move
        if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            if (target - pos == 2) {
                BOARD[target - 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[target + 1] = PIECES::EMPTY;
            }
            else if (pos - target) {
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
    
    int CASTLING_MOVE_UPDATE(int pos)
    {
        if ((VALID_CASTLE_BOOLS[0] || VALID_CASTLE_BOOLS[1]) &&
            BOARD[pos] == PIECES::W_KING)
        {
            VALID_CASTLE_BOOLS[0] = false;
            VALID_CASTLE_BOOLS[1] = false;

            return 3;
        }
        else if ((VALID_CASTLE_BOOLS[2] || VALID_CASTLE_BOOLS[3]) &&
            BOARD[pos] == PIECES::B_KING)
        {
            VALID_CASTLE_BOOLS[2] = false;
            VALID_CASTLE_BOOLS[3] = false;

            return -3;
        }
        else if (VALID_CASTLE_BOOLS[0] && pos == POS::H1)
        {
            VALID_CASTLE_BOOLS[0] = false; 
            return 1;
        }
        else if (VALID_CASTLE_BOOLS[2] && pos == POS::H8)
        {
            VALID_CASTLE_BOOLS[2] = false;
            return -1;
        }
        else if (VALID_CASTLE_BOOLS[1] && pos == POS::A1)
        {
            VALID_CASTLE_BOOLS[1] = false;
            return 2;
        }
        else if (VALID_CASTLE_BOOLS[3] && pos == POS::A8)
        {
            VALID_CASTLE_BOOLS[3] = false;
            return -2;
        }

        return 0;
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

    const int* GET_BOARD() 
    {
        return BOARD;
    }
    
    void SHOW_BOARD() {
        clearScreen();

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
        if (((WHITE_TURN) ? isWhite(move.pos) : !isWhite(move.pos)) &&
            (BOARD[move.pos] != PIECES::EMPTY && BOARD[move.pos] != PIECES::OFF) &&
            (BOARD[move.target] != PIECES::OFF || ((WHITE_TURN) ? !isWhite(move.target) : isWhite(move.target))))
        {           
            CASTLING_RIGHT_CHECK(move.pos, move.target);
            
            // ---- Add to Caslting Move log ----
            int code = CASTLING_MOVE_UPDATE(move.pos);
            
            if (code == 3) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {0,1}, 1 };
            }
            else if (code == -3) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {2, 3}, 1 };
            }
            else if (code == 1) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {0}, 0 };
            }
            else if (code == 2) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {1}, 0 };
            }
            else if (code == -1) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {2}, 0 };
            }
            else if (code == -2) {
                CAST_BOOL_LOG[++CAST_BOOL_TRACKER] = { HISTORY_TRACKER + 1, {3}, 0 };
            }
            
            // ---- Actually updating the move ----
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
        WHITE_TURN = !WHITE_TURN;
        if (HISTORY_TRACKER == -1) return false;

        Move move = HISTORY[HISTORY_TRACKER].move;

        // ---------- Updating physically on BOARD ---------
        
        // Updating Rook if there was a castling move
        if (move.piece == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            if (move.target - move.pos == 2) {
                BOARD[move.target + 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target - 1] = PIECES::EMPTY;
            }
            else if (move.pos - move.target) {
                BOARD[move.target - 2] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target + 1] = PIECES::EMPTY;
            }
        }
        
        // Check if a Piece was captured on this move
        if (CAP_PIECE_TRACKER > -1 && CAP_PIECE_LOG[CAP_PIECE_TRACKER].MOVE_NUM == HISTORY_TRACKER)
        {
            if (move.target == CAP_PIECE_LOG[CAP_PIECE_TRACKER].target) 
            {
                BOARD[move.target] = CAP_PIECE_LOG[CAP_PIECE_TRACKER--].PIECE;
            }
            else
            {
                BOARD[(WHITE_TURN) ? (move.target + 10) : (move.target - 10)] = CAP_PIECE_LOG[CAP_PIECE_TRACKER--].PIECE;
                BOARD[move.target] = PIECES::EMPTY;
            }
        }
        else {
            BOARD[move.target] = PIECES::EMPTY;
        }

        // Returning the Piece to where it was...
        BOARD[move.pos] = move.piece;

        // ---------- Switching Castle bools -----------
        if (CAST_BOOL_TRACKER > -1 && CAST_BOOL_LOG[CAST_BOOL_TRACKER].MOVE_NUM == HISTORY_TRACKER) {
            for (int i = 0; 
                i <= CAST_BOOL_LOG[CAST_BOOL_TRACKER].TRACKER; 
                i++) 
            {
                VALID_CASTLE_BOOLS[CAST_BOOL_LOG[CAST_BOOL_TRACKER].BOOLS_CHANGED[i]] = !VALID_CASTLE_BOOLS[CAST_BOOL_LOG[CAST_BOOL_TRACKER].BOOLS_CHANGED[i]];
                CAST_BOOL_TRACKER--;
            }
        }

        // ---------- Decrement the MOVES Tracker ------------
        HISTORY_TRACKER--;

        return true;
    }

    void SHOW_CAPTURED_MOVE()
    {
        std::cout << "\n ----------- Captured Piece Log -----------\n";

        if (CAP_PIECE_TRACKER == -1) {
            std::cout << "No Pieces were captured\nYET!!" << std::endl;
        }
        else {
            for (int i = 0; i <= CAP_PIECE_TRACKER; i++) {
                std::cout << CAP_PIECE_LOG[i].PIECE << "    |    " << CAP_PIECE_LOG[i].MOVE_NUM << std::endl;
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
};
