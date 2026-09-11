#pragma once

// BUILT in
#pragma once
#include <iostream>

// DEFINED
#include "types.h"
#include "board.h"

class MOVE_GENERATOR {
private:

	const int* BOARD;
	bool wTURN = true;
	const bool* CASTLE_BOOLS;
	bool isCHECK = false;

	Move ALL_MOVES[256];
	int MOVES_track = -1;

	Move Prev_MOVES[256];
	int prev_MOVE_track = -1;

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
		FORWARD(POS);
		BACKWARD(POS);
		LEFT(POS);
		RIGHT(POS);
	}

	void GENERATE_BISHOP(const int POS)
	{
		FORWARD_LEFT(POS);
		FORWARD_RIGHT(POS);
		BACKWARD_RIGHT(POS);
		BACKWARD_LEFT(POS);
	}

	void GENERATE_QUEEN(const int POS)
	{
		// Straight
		FORWARD(POS);
		BACKWARD(POS);
		LEFT(POS);
		RIGHT(POS);

		// Diagonal
		FORWARD_LEFT(POS);
		FORWARD_RIGHT(POS);
		BACKWARD_RIGHT(POS);
		BACKWARD_LEFT(POS);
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

	void GENERATE_KNIGHT(const int POS)
	{
		VERTICAL_KN(POS);
		HORIZONTAL_KN(POS);
	}

	void GENERATE_KING(const int POS)
	{
		// castling moves
		if ((wTURN) ? CASTLE_BOOLS[0] : CASTLE_BOOLS[2])
			KING_SIDE_CASTLING(POS);
		
		if ((wTURN) ? CASTLE_BOOLS[1] : CASTLE_BOOLS[3])
			QUEEN_SIDE_CASTLING(POS);

		// Moves
		KING_MOVE_CHECK(POS, POS + Direct[0]);
		KING_MOVE_CHECK(POS, POS + Direct[1]);
		KING_MOVE_CHECK(POS, POS + Direct[2]);
		KING_MOVE_CHECK(POS, POS + Direct[3]);

		KING_MOVE_CHECK(POS, POS + (Direct[0] + Direct[1]));
		KING_MOVE_CHECK(POS, POS + (Direct[0] + Direct[3]));
		KING_MOVE_CHECK(POS, POS + (Direct[2] + Direct[1]));
		KING_MOVE_CHECK(POS, POS + (Direct[2] + Direct[3]));
	}

	// Infinite scoped pieces going straight...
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

	void ADD_MOVE(const int from, const int to)
	{
		// Check test...
		if (BOARD[to] == ((wTURN) ? PIECES::B_KING : PIECES::W_KING))
			isCHECK = true;
		
		// add moves only if isCHECK == false
		if (!isCHECK)
			ALL_MOVES[++MOVES_track] = { BOARD[from], from, to };
		else return;
	}

	// castling checking functions
	void KING_SIDE_CASTLING(const int POS)
	{
		// Check weather other pieces are not in between
		int dir = Direct[1];
		for (int i = 1; i <= 2; i++)
		{
			if (BOARD[POS + dir] != PIECES::EMPTY)
				return;
		}

		// Check weather opp piece isnt attacking
		for (int i = 1; i <= 2; i++)
		{
			if (CHECK_ATTACK(POS + dir))
			{
				return;
			}
		}

		ADD_MOVE(POS, POS + (2 * dir));
	}

	void QUEEN_SIDE_CASTLING(const int POS)
	{
		// Check weather other pieces are not in between
		int dir = Direct[3];
		for (int i = 1; i <= 3; i++)
		{
			if (BOARD[POS + dir] != PIECES::EMPTY)
				return;
		}

		// Check weather opp piece isnt attacking
		for (int i = 1; i <= 3; i++)
		{
			if (CHECK_ATTACK(POS + dir))
			{
				return;
			}
		}

		ADD_MOVE(POS, POS + (2 * dir));
	}

	// King functions
	void KING_MOVE_CHECK(const int to, const int POS)
	{
		if (BOARD[POS] == PIECES::OFF)
		{
			return;
		}
		else if (BOARD[POS] == PIECES::EMPTY)
		{
			if (!IS_ATTACKER(POS))
				ADD_MOVE(to, POS);
			return;
		}
		else if ((wTURN) ? isWhite(POS) : !isWhite(POS))
		{
			return;
		}
		else if ((wTURN) ? !isWhite(POS) : isWhite(POS))
		{
			if (!IS_ATTACKER(POS))
				ADD_MOVE(to, POS);
			return;
		}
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
			BOARD[POS + alpha] != PIECES::EMPTY && BOARD[POS + alpha] != PIECES::OFF)
			ADD_MOVE(POS, POS + alpha);
		if (((wTURN) ? !isWhite(POS + beta) : isWhite(POS + beta)) &&
			BOARD[POS + beta] != PIECES::EMPTY && BOARD[POS + beta] != PIECES::OFF)
			ADD_MOVE(POS, POS + beta);
	}

	void CHECK_enPesant(const int POS)
	{
		// 1. check if the piece is on the desired square
		// 2. check if opp. pawn on left/right
		// 3. check if opp. played that latest move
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

	// Knight functions
	void VERTICAL_KN(const int POS)
	{
		// Top
		int alpha = 2 * Direct[0] + Direct[1];
		int beta = 2 * Direct[0] + Direct[3];

		if (KN_MOVE_CHECK(POS + alpha))
			ADD_MOVE(POS, POS + alpha);
		if (KN_MOVE_CHECK(POS + beta))
			ADD_MOVE(POS, POS + beta);

		// Bottom
		alpha = 2 * Direct[2] + Direct[1];
		beta = 2 * Direct[2] + Direct[3];

		if (KN_MOVE_CHECK(POS + alpha))
			ADD_MOVE(POS, POS + alpha);
		if (KN_MOVE_CHECK(POS + beta))
			ADD_MOVE(POS, POS + beta);
	}

	void HORIZONTAL_KN(const int POS)
	{
		// left
		int alpha = 2 * Direct[3] + Direct[0];
		int beta = 2 * Direct[3] + Direct[2];

		if (KN_MOVE_CHECK(POS + alpha))
			ADD_MOVE(POS, POS + alpha);
		if (KN_MOVE_CHECK(POS + beta))
			ADD_MOVE(POS, POS + beta);

		// Bottom
		alpha = 2 * Direct[1] + Direct[0];
		beta = 2 * Direct[1] + Direct[2];

		if (KN_MOVE_CHECK(POS + alpha))
			ADD_MOVE(POS, POS + alpha);
		if (KN_MOVE_CHECK(POS + beta))
			ADD_MOVE(POS, POS + beta);
	}

	bool KN_MOVE_CHECK(const int POS)
	{
		// Empty
		if ((BOARD[POS] == PIECES::EMPTY ||
			((wTURN) ? !isWhite(POS) : isWhite(POS))) && BOARD[POS] != PIECES::OFF)
			return true;
		else return false;
	}

	// Attack Check
	bool CHECK_ATTACK(const int POS)
	{
		//CHECK_QUEEN(POS);
		if (INFINITE_CHECK(POS))
			return true;
		else if (KNIGHT_CHECK(POS))
			return true;
		else if (PAWN_CHECK(POS))
			return true;
		else if (KING_CHECK(POS))
			return true;
		else return false;
	}

	bool INFINITE_CHECK(const int POS)
	{
		// Forward
		bool flag = true;
		for (int i = 1; flag == true; i++) 
		{
			int target = POS + (Direct[0] * i);
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// Backward
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = POS + (Direct[2] * i);
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// left
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = POS + (Direct[3] * i);
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// right
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = POS + (Direct[1] * i);
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// Forward-Left
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = (POS - (10 * i)) - i;
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// Forward-Right
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = (POS - (10 * i)) + i;
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// Backward-Right
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = (POS + (10 * i)) + i;
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}

		// Backward-Left
		flag = true;
		for (int i = 1; flag == true; i++)
		{
			int target = (POS + (10 * i)) - i;
			if (IS_ATTACKER(target) && CHECK_ROOK_OR_QUEEN(target))
				return true;
			else if ((wTURN) ? isWhite(target) : !isWhite(target))
				break;
		}
		return false;
	}

	bool KNIGHT_CHECK(const int POS)
	{
		// Top
		int alpha = 2 * Direct[0] + Direct[1];
		int beta = 2 * Direct[0] + Direct[3];

		if (IS_ATTACKER(POS + alpha) || IS_ATTACKER(POS + beta))
			return true;

		// Bottom
		alpha = 2 * Direct[2] + Direct[1];
		beta = 2 * Direct[2] + Direct[3];

		if (IS_ATTACKER(POS + alpha) || IS_ATTACKER(POS + beta))
			return true;

		// left
		alpha = 2 * Direct[3] + Direct[0];
		beta = 2 * Direct[3] + Direct[2];

		if (IS_ATTACKER(POS + alpha) || IS_ATTACKER(POS + beta))
			return true;

		// Bottom
		alpha = 2 * Direct[1] + Direct[0];
		beta = 2 * Direct[1] + Direct[2];

		if (IS_ATTACKER(POS + alpha) || IS_ATTACKER(POS + beta))
			return true;
	}

	bool PAWN_CHECK(const int POS)
	{
		int alpha = Direct[0] + Direct[1];
		int beta = Direct[0] + Direct[3];

		if ((IS_ATTACKER(POS + alpha) && CHECK_IFPAWN(POS + alpha)) ||
			(IS_ATTACKER(POS + beta) && CHECK_IFPAWN(POS + beta)))
			return true;
		else return false;
	}

	bool KING_CHECK(const int POS)
	{
		if ((IS_ATTACKER(POS + Direct[0]) && CHECK_KING(POS + Direct[0])) ||
			(IS_ATTACKER(POS + Direct[1]) && CHECK_KING(POS + Direct[1])) ||
			(IS_ATTACKER(POS + Direct[2]) && CHECK_KING(POS + Direct[2])) ||
			(IS_ATTACKER(POS + Direct[3]) && CHECK_KING(POS + Direct[3])) ||
			(IS_ATTACKER(POS + (Direct[0] + Direct[1])) && CHECK_KING(POS + (Direct[0] + Direct[1]))) ||
			(IS_ATTACKER(POS + (Direct[0] + Direct[3])) && CHECK_KING(POS + (Direct[0] + Direct[3]))) ||
			(IS_ATTACKER(POS + (Direct[2] + Direct[1])) && CHECK_KING(POS + (Direct[2] + Direct[1]))) ||
			(IS_ATTACKER(POS + (Direct[2] + Direct[3])) && CHECK_KING(POS + (Direct[2] + Direct[3]))))
			return true;
		else return false;
	}

	// Piece checks
	bool CHECK_ROOK_OR_QUEEN(int target)
	{
		if ((wTURN) ? ((BOARD[target] == PIECES::B_QUEEN) || (BOARD[target] == PIECES::B_ROOK)) : ((BOARD[target] == PIECES::W_QUEEN) || (BOARD[target] == PIECES::W_ROOK)))
			return true;
		else return false;
	}

	bool CHECK_BISHOP_OR_QUEEN(int target)
	{
		if ((wTURN) ? ((BOARD[target] == PIECES::B_QUEEN) || (BOARD[target] == PIECES::B_BISHOP)) : ((BOARD[target] == PIECES::W_QUEEN) || (BOARD[target] == PIECES::W_BISHOP)))
			return true;
		else return false;
	}

	bool CHECK_IFPAWN(int target)
	{
		if ((wTURN) ? (BOARD[target] == PIECES::B_PAWN) : (BOARD[target] == PIECES::W_PAWN))
			return true;
		else return false;
	}

	bool CHECK_KING(int target)
	{
		if ((wTURN) ? (BOARD[target] == PIECES::B_KING) : (BOARD[target] == PIECES::W_KING))
			return true;
		else return false;
	}

	// common attack check functions
	bool IS_ATTACKER(const int target)
	{
		if (BOARD[target] == PIECES::OFF) 
			return false;
		else if (BOARD[target] == PIECES::EMPTY) 
			return false;
		else if ((wTURN) ? !isWhite(target) : isWhite(target))
			return true;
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

		// Empty the move store
		MOVES_track = -1;

		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;
			if (TURN)
			{
				switch (BOARD[POS])
				{
				case PIECES::W_PAWN: GENERATE_PAWN(POS);
					break;
				case PIECES::W_KNIGHT: GENERATE_KNIGHT(POS);
					break;
				case PIECES::W_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::W_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::W_QUEEN: GENERATE_QUEEN(POS);
					break;
				case PIECES::W_KING: GENERATE_KING(POS);
					break;
				}
			}
			else
			{
				switch (BOARD[POS])
				{
				case PIECES::B_PAWN: GENERATE_PAWN(POS);
					break;
				case PIECES::B_KNIGHT: GENERATE_KNIGHT(POS);
					break;
				case PIECES::B_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::B_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::B_QUEEN: GENERATE_QUEEN(POS);
					break;
				case PIECES::B_KING: GENERATE_KING(POS);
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