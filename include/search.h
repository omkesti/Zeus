#pragma once

// BUILT-IN
#include <iostream>

// TYPES
#include "types.h"
#include "board.h"
#include "movegen.h"

class SEARCH {
private:
	CHESS_BOARD*		CHESS;
	MOVE_GENERATOR*		GENERATOR;

	// ------------- Important variables defined from BOARD and MOVEGEN classes ------------


	// ------------- Methods ------------
	bool isWhite(const int POS)
	{
		if (CHESS->BOARD[POS] >= 1 && CHESS->BOARD[POS] <= 6)
			return true;
		else return false;
	}

	void MINIMAX_ALPHABETA() {}

	int EVALUATE()
	{
		int SCORE = 0;
		CHESS_BOARD CHESS = *(this->CHESS);

		for (int POS = 21; POS < 99; POS++)
		{
			if (CHESS.BOARD[POS] == PIECES::EMPTY || CHESS.BOARD[POS] == PIECES::OFF) continue;
			
			switch (CHESS.BOARD[POS])
			{
			case PIECES::W_PAWN: SCORE += MATERIAL::PAWN;
				break;
			case PIECES::W_KNIGHT: SCORE += MATERIAL::KNIGHT;
				break;
			case PIECES::W_BISHOP: SCORE += MATERIAL::BISHOP;
				break;
			case PIECES::W_ROOK: SCORE += MATERIAL::ROOK;
				break;
			case PIECES::W_QUEEN: SCORE += MATERIAL::QUEEN;
				break;
			case PIECES::W_KING: SCORE += MATERIAL::KING;
				break;
			case PIECES::B_PAWN: SCORE -= MATERIAL::PAWN;
				break;
			case PIECES::B_KNIGHT: SCORE -= MATERIAL::KNIGHT;
				break;
			case PIECES::B_BISHOP: SCORE -= MATERIAL::BISHOP;
				break;
			case PIECES::B_ROOK: SCORE -= MATERIAL::ROOK;
				break;
			case PIECES::B_QUEEN: SCORE -= MATERIAL::QUEEN;
				break;
			case PIECES::B_KING: SCORE -= MATERIAL::KING;
				break;
			}
		}

		return SCORE;
	}

	bool IS_VALID_MOVE(Move move)
	{
		// ------ Make Move -------
		CHESS->MAKE_MOVE(move);

		// ------ Check if the King is left under attack -------
		int KING = (CHESS->WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING;

		for (int POS = 21; POS < 99; POS++)
		{
			if (CHESS->BOARD[POS] == PIECES::EMPTY || CHESS->BOARD[POS] == PIECES::OFF) continue;

			if (CHESS->BOARD[POS] == KING)
			{
				// Illegal move (KING left under check)
				if (GENERATOR->CHECK_ATTACK(POS))
				{
					CHESS->UNMAKE_MOVE();
					return false;
				}
				else { return true; }
			}
		}
	}

	Node* GAME_TREE_BUILDER(int depth)
	{
		//Node* root = new Node();
	}

public:
	SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN)
	{
		this->CHESS =		CHESS;
		this->GENERATOR =	GEN;
	}

	Move FIND_BEST_MOVE()
	{
		// Build tree

		// Minimax Algo

	}

	void DISPLAY_SCORE()
	{
		std::cout << "\n------------------------------------------------------" << std::endl;
		std::cout << "SCORE: " << EVALUATE() << std::endl;
		std::cout << "------------------------------------------------------" << std::endl;
	}
};