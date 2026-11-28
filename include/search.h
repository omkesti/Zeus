#pragma once

// BUILT-IN
#include <iostream>

// TYPES
#include "types.h"
#include "board.h"
#include "movegen.h"
#include "gametree.h"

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

	Move MINIMAX(GAME_TREE && TREE, int DEPTH)
	{
		return GET_BEST(TREE.get_ROOT(), DEPTH);
	}

	Move GET_BEST(GAME_TREE::Node* state = nullptr, int DEPTH)
	{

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

	GAME_TREE* GAME_TREE_BUILDER(int depth)
	{
		GAME_TREE TREE(*CHESS);
		TREE.BUILD_GAMETREE(5, GENERATOR);
	}

public:
	SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN)
	{
		this->CHESS =		CHESS;
		this->GENERATOR =	GEN;
	}

	Move FIND_BEST_MOVE(int DEPTH)
	{
		// 1. Build tree
		// 2. Minimax Algo

		GAME_TREE* TREE = GAME_TREE_BUILDER(DEPTH);

		Move FINAL_MOVE = MINIMAX(*TREE, DEPTH);
	}

	void DISPLAY_SCORE()
	{
		EVALUATE eval(*CHESS);
		std::cout << "\n------------------------------------------------------" << std::endl;
		std::cout << "SCORE: " << eval.GET_EVAL() << std::endl;
		std::cout << "------------------------------------------------------" << std::endl;
	}
};