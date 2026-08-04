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
	const bool* CASTLE_BOOLS;

	Move ALL_MOVES[256];
	int MOVES_track = -1;

	const Move* ALLMOVE_LOG;
	const int* movelog_tracker;

	int Direct[4] = { -10, 1, 10, -1 };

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

	void GENERATE_PAWN(const int POS)
	{
		// Check piece at starting position
		if (wTURN)
		{
			if (POS >= 81 && POS <= 88)
				PAWN_BLOCK_CHECK(POS, 2);
			else
				PAWN_BLOCK_CHECK(POS, 1);
		}
		else
		{
			if (POS >= 31 && POS <= 38)
				PAWN_BLOCK_CHECK(POS, 2);
			else
				PAWN_BLOCK_CHECK(POS, 1);
		}

		// Check En pesant
		CHECK_enPesant(POS);

		// Check attack
		CHECK_PAWN_ATTACK(POS);
	}

	void GENERATE_KING(const int POS)
	{
		CHECK_CASTLING(POS);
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

	// castling checking functions
	void CHECK_CASTLING(const int& POS)
	{

	}


	// Pawn Functions
	void PAWN_BLOCK_CHECK(int POS, int steps)
	{
		int dir = (wTURN) ? Direct[0] : Direct[2];
		for (int i = 1; i <= steps; i++)
		{
			if (BOARD[POS + dir] == PIECES::EMPTY)
				ADD_MOVE(POS, POS + (i * dir));
			else
				break;
		}
	}

	void CHECK_PAWN_ATTACK(const int POS)
	{
		int alpha = (wTURN) ? Direct[0] + Direct[1] : Direct[2] + Direct[1];
		int beta = (wTURN) ? Direct[0] + Direct[3] : Direct[2] + Direct[3];

		if (((wTURN) ? !isWhite(POS + alpha) : isWhite(POS + alpha)) && 
			BOARD[POS + alpha] != PIECES::EMPTY)
			ADD_MOVE(POS, POS + alpha);
		if (((wTURN) ? !isWhite(POS + beta) : isWhite(POS + beta)) &&
			BOARD[POS + alpha] != PIECES::EMPTY)
			ADD_MOVE(POS, POS + beta);
	}

	void CHECK_enPesant(const int POS)
	{
		// 1. check if the piece is on the desired square
		// 2. check if opp. pawn on left/right
		// 3. check if opp. played that latest move
		// 4. check if the attacking squares are empty
		// 5. kill the opp. pawn

		if (isWhite(POS))
		{
			if (POS >= 51 && POS <= 58)
			{
				CHECK_OPP_PAWN(POS);
			}
		}
		else
		{
			if (POS >= 61 && POS <= 68)
			{
				CHECK_OPP_PAWN(POS);
			}
		}
	}

	void CHECK_OPP_PAWN(const int POS)
	{
		int left = Direct[3];
		int right = Direct[1];

		if ((wTURN) ? !isWhite(POS + left) : isWhite(POS + left))
		{
			int alpha = (wTURN) ? left + Direct[0] : left + Direct[2];

				if (CHECK_LAST_PAWNMOVE(POS + left))
					ADD_MOVE(POS, POS + alpha);
		}
		else if ((wTURN) ? !isWhite(POS + right) : isWhite(POS + right))
		{
			int beta = (wTURN) ? right + Direct[0] : right + Direct[2];

				if (CHECK_LAST_PAWNMOVE(POS + right))
					ADD_MOVE(POS, POS + beta);
		}
	}

	bool CHECK_LAST_PAWNMOVE(const int POS)
	{
		if (wTURN)
		{
			if ((ALLMOVE_LOG[*movelog_tracker].pos >= 31 && ALLMOVE_LOG[*movelog_tracker].pos <= 38) &&
				(ALLMOVE_LOG[*movelog_tracker].target == POS))
				return true;
		}
		else
		{
			if ((ALLMOVE_LOG[*movelog_tracker].pos >= 81 && ALLMOVE_LOG[*movelog_tracker].pos <= 88) &&
				(ALLMOVE_LOG[*movelog_tracker].target == POS))
				return true;
		}
		return false;
	}

public:

	MOVE_GENERATOR(const int* board, const bool* valid_bools, Move_log* move_get)
	{
		BOARD = board;
		CASTLE_BOOLS = valid_bools;
		ALLMOVE_LOG = move_get->MOVE_LOG;
		movelog_tracker = move_get->tracker;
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
				case PIECES::W_PAWN:GENERATE_PAWN(POS);
					break;
				case PIECES::W_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::W_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::W_QUEEN: GENERATE_QUEEN(POS);
				}
			}
			else
			{
				switch (BOARD[POS])
				{
				case PIECES::B_PAWN: GENERATE_PAWN(POS);
					break;
				case PIECES::B_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::B_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::B_QUEEN: GENERATE_QUEEN(POS);
					break;
				}
			}
		}
	}

	void SHOW_ALLMOVES()
	{
		std::cout << "\n---- Move Gen Log ----";
		std::cout << "\nPiece - From - To\n";
		for (int i = 0; i <= MOVES_track; i++)
		{
			std::cout << ALL_MOVES[i].piece << "  |  " <<
				ALL_MOVES[i].pos << "  |  " <<
				ALL_MOVES[i].target << std::endl;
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