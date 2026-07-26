#pragma once

// built-in
#include <iostream>
#include <vector>

// defined
#include "types.h"

class CHESS_BOARD
{
private:
    void PIECE_MOVE(int pos, int target)
    {
        BOARD[target] = BOARD[pos];
        BOARD[pos] = PIECES::EMPTY;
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
        ADD_MOVE(BOARD[pos], pos, target);
        PIECE_MOVE(pos, target);
        white_move = !white_move;
    }

    void CASTLING_MOVE_UPDATE(int pos)
    {
        if (!W_KING && BOARD[pos] == PIECES::W_KING)
            W_KING = true;
        else if (!W_ROOK && BOARD[pos] == PIECES::W_ROOK)
            W_ROOK = true;
        else if (!B_KING && BOARD[pos] == PIECES::B_KING)
            B_KING = true;
        else if (!B_ROOK && BOARD[pos] == PIECES::B_ROOK)
            B_ROOK = true;
    }

    void INVALID()
    {
        std::cout << "\nInvalid Move Played.\n";
    }

protected:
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

    Move MOVE_LOG[512];
    int move_track = -1;

    bool white_move = true;
    bool W_KING = false;
    bool W_ROOK = false;
    bool B_KING = false;
    bool B_ROOK = false;

public:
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

    void ADD_MOVE(int pic, int pos, int target)
    {
        MOVE_LOG[++move_track] = {pic, pos, target};
    }

    void SHOW_MOVE_LOG()
    {
        for (int i = 0; i <= move_track; i++)
        {
            std::cout << MOVE_LOG[i].piece << "  |  " <<
                MOVE_LOG[i].pos << "  |  " <<
                MOVE_LOG[i].target << std::endl;
        }
    }

    bool CHECK_TURN(int pos)
    {
        if (white_move)
        {
            if (BOARD[pos] >= PIECES::W_PAWN &&
                BOARD[pos] <= PIECES::W_KING)
                return 1;
            else return 0;
        }
        else
        {
            if (BOARD[pos] >= PIECES::B_PAWN &&
                BOARD[pos] <= PIECES::B_KING)
                return 1;
            else return 0;
        }
    }

    bool MAKE_MOVE(int pos, int target)
    {
        if (CHECK_TURN(pos) &&
            BOARD[pos] != PIECES::EMPTY && 
            target != PIECES::OFF)
        {
            //if (BOARD[pos] == PIECES::W_KING &&
            //    (pos == POS::E1 || pos == POS::E8))
            //{
            //    if (VALID_CASTLE(pos, target))
            //    {
            //        UPDATE_MOVE(pos, target);
            //        return true;
            //    }
            //    else
            //    {
            //        std::cout << "Invalid." << std::endl;
            //        return false;
            //    }
            //}
            
            CASTLING_MOVE_UPDATE(pos);
            UPDATE_MOVE(pos, target);
            return 1;
        }
        else
        {
            INVALID();
            return false;
        }
    }
};

//class CASTLE : public CHESS_BOARD 
//{
//public:
//    bool VALID_CASTLE(const int& pos, const int& target) override
//    {
//        // King side castling...
//        if ((pos == POS::E1 && target == POS::G1) ||
//            (pos == POS::E8 && target == POS::G8))
//        {
//            return CASTLE_KINGSIDE(pos, target);
//        }
//        else return false;
//    }
//
//private:
//    bool CASTLE_KINGSIDE (const int& pos, const int& target)
//    {
//        // check if the king or the rook has ever moved
//        if (ISMOVE(pos) || 
//            ISMOVE((white_move) ? POS::H1 : POS::H8)) 
//            return 0;
//
//        // check if there exists any pieces between them
//        if (PIECE_EXISTS_BTW(pos, 1))
//            return 0;
//
//        // check if any opponent piece have access on the king squares
//        // yet to implement
//
//        return 1;
//    }
//
//    bool ISMOVE(const int& pos)
//    {
//        for (int i = 0; i <= move_track; i++)
//        {
//            if (pos == MOVE_LOG[i].pos || 
//                pos == MOVE_LOG[i].target)
//                return 1;
//        }
//
//        //for (const auto& val: MOVE_LOG)
//        //{
//        //    if (pos == val[1] || pos == val[2])
//        //        return 1;
//        //}
//        return 0;
//    }
//
//    bool PIECE_EXISTS_BTW(const int& pos, const bool &side)
//    {
//        int it = (side) ? 3 : 4;
//        for (int i = 1; i < it; i++)
//        {
//            if (side)
//            {
//                if (BOARD[pos + i] != PIECES::EMPTY)
//                    return true;
//            }
//            else
//            {
//                if (BOARD[pos - i] != PIECES::EMPTY)
//                    return true;
//            }
//        }
//        return false;
//    }
//};