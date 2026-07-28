#pragma once

// BUILT in
#include <iostream>

// DEFINED
#include "types.h"
#include "board.h"

class MOVE_GENERATOR {
private:
	
	const int* BOARD;
	bool wTURN = true;
	
	Move ALL_MOVES[256];
	int MOVES_track = -1;

	bool isWhite(const int POS)
	{
		if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
			return true;
		else return false;
	}
	
	// Pieces
	void GENERATE_ROOK(const int POS)
	{
		CHECK_STRAIGHT(POS);
	}

	void GENERATE_BISHOP(const int POS)
	{
		CHECK_DIAGONAL(POS);
	}

	void GENERATE_QUEEN(const int POS)
	{
		CHECK_STRAIGHT(POS);
		CHECK_DIAGONAL(POS);
	}

	// Infinite scoped pieces going straight...
	void CHECK_STRAIGHT(const int POS)
	{
		FORWARD(POS);
		BACKWARD(POS);
		LEFT(POS);
		RIGHT(POS);
	}

	void FORWARD(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, POS - (10 * i)))
				flag = true;
		}
	}

	void BACKWARD(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, POS + (10 * i)))
				flag = true;
		}
	}

	void LEFT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, POS - i))
				flag = true;
		}
	}

	void RIGHT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, POS + i))
				flag = true;
		}
	}

	// Infinite scoped pieces going diagonal
	void CHECK_DIAGONAL(const int POS)
	{
		FORWARD_LEFT(POS);
		FORWARD_RIGHT(POS);
		BACKWARD_RIGHT(POS);
		BACKWARD_LEFT(POS);
	}

	void FORWARD_LEFT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, (POS - (10 * i)) - i))
				flag = true;
		}
	}

	void FORWARD_RIGHT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, (POS - (10 * i)) + i))
				flag = true;
		}
	}

	void BACKWARD_RIGHT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, (POS + (10 * i)) + i))
				flag = true;
		}
	}

	void BACKWARD_LEFT(const int POS)
	{
		bool flag = false;
		for (int i = 1; flag == false; i++)
		{
			if (MOVE_CHECK(POS, (POS + (10 * i)) - i))
				flag = true;
		}
	}

	// common functions
	bool MOVE_CHECK(const int to, const int POS)
	{
		if (BOARD[POS] == PIECES::OFF)
		{
			return true;
		}
		else if (BOARD[POS] == PIECES::EMPTY)
		{
			ADD_MOVE(to, POS);
			return false;
		}
		else if ((wTURN) ? isWhite(POS) : !isWhite(POS))
		{
			return true;
		}
		else if ((wTURN) ? !isWhite(POS) : isWhite(POS))
		{
			ADD_MOVE(to, POS);
			return true;
		}
	}

	void ADD_MOVE(const int to, const int POS)
	{
		ALL_MOVES[++MOVES_track] = { BOARD[to], to, POS };
	}

public:

	MOVE_GENERATOR(const int* board)
	{
		BOARD = board;
	}

	void GENERATE_ALL(const int* board, const bool TURN)
	{
		// TURN holds bool value
		// TURN = 1 ----- White move
		// TURN = 0 ----- Black move

		wTURN = TURN;

		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY) continue;
			if (TURN)
			{
				switch (BOARD[POS])
				{
				case 3: GENERATE_BISHOP(POS);
					break;
				case 4: GENERATE_ROOK(POS);
					break;
				case 5: GENERATE_QUEEN(POS);
				}
			}
			else
			{
				switch (BOARD[POS])
				{
				case 9: GENERATE_BISHOP(POS);
					break;
				case 10: GENERATE_ROOK(POS);
					break;
				case 11: GENERATE_QUEEN(POS);
					break;
				}
			}
			
		}
	}
	
	void SHOW_ALLMOVES()
	{
		for (int i = 0; i <= MOVES_track; i++)
		{
			std::cout << ALL_MOVES[i].piece << "  |  " <<
				ALL_MOVES[i].pos << "  |  " <<
				ALL_MOVES[i].target << std:: endl;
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