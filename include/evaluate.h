#pragma once

#include <iostream>
#include "board.h"

class EVALUATE {
private:
	int score = 0;
	int *BOARD = nullptr;

public:
	EVALUATE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() } {}

	EVALUATE() {};

	void set_board(int* board) {
		BOARD = board;
	}

	EVALUATE (EVALUATE&& eval)
		: score{ std::move(eval.score) }, BOARD{ eval.BOARD } {
		eval.score = 0;
		eval.BOARD = nullptr;
	}

	

	int GET_EVAL()
	{
		int SCORE = 0;

		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY || 
				BOARD[POS] == PIECES::OFF) 
				continue;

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
};