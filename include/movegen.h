#pragma once

// BUILT in
#include <iostream>

// DEFINED
#include "types.h"
#include "board.h"

class MOVE_GENERATOR {
private:
	
	Move ALL_MOVES[256];
	int MOVES_track = -1;

	void GENERATE_ROOK(const int POS)
	{
		CHECK_STRAIGHT(POS);
	}

	void CHECK_STRAIGHT(const int POS)
	{
		FORWARD(POS);
		//BACKWARD(POS);
		//LEFT(POS);
		//RIGHT(POS);
	}

	void FORWARD(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == true; i++)
		{
			MOVE_CHECK(POS + (10*i));
		}
	}

	bool MOVE_CHECK(const int POS)
	{
		
	}

public:

	void GENERATE_ALL(const int* BOARD, const bool TURN)
	{
		// TURN holds bool value
		// TURN = 1 ----- White move
		// TURN = 0 ----- Black move

		for (int POS = 21; POS < 99; POS++)
		{
			if (TURN)
			{
				if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
				{
					switch (BOARD[POS])
					{
					case 4: GENERATE_ROOK(POS);
					}
				}
			}
		}
	}
	
	
	
	
	
	
	
	
	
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
//    bool CASTLE_KINGSIDE(const int& pos, const int& target)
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
//    bool PIECE_EXISTS_BTW(const int& pos, const bool& side)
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
};