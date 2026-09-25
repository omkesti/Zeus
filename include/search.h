#pragma once

// BUILT-IN
#include <iostream>

// TYPES
#include "types.h"
#include "board.h"
#include "movegen.h"

class SEARCH {
private:
	CHESS_BOARD		CHESS;
	MOVE_GENERATOR	GENERATOR;

	// ------------- Important variables defined from BOARD and MOVEGEN classes ------------
	const int*	BOARD;

	// ------------- Methods ------------
	bool isWhite(const int POS)
	{
		if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
			return true;
		else return false;
	}

	void MINIMAX_ALPHABETA() {}

	int EVALUATE()
	{
		int SCORE = 0;

		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;
			if (isWhite(POS))
			{
				switch (BOARD[POS])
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
				}
			}
			else
			{
				switch (BOARD[POS])
				{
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
		}

		return SCORE;
	}

public:
	SEARCH(CHESS_BOARD CHESS, MOVE_GENERATOR GEN)
	{
		this->CHESS =		CHESS;
		this->GENERATOR =	GEN;

		this->BOARD =		CHESS.GET_BOARD();
	}

	void FIND_BEST_MOVE()
	{

	}

	void DISPLAY_SCORE()
	{
		std::cout << "\n------------------------------------------------------" << std::endl;
		std::cout << "SCORE: " << EVALUATE() << std::endl;
		std::cout << "------------------------------------------------------" << std::endl;
	}
};