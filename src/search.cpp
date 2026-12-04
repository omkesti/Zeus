#include <iostream>

#include "../include/search.h"
#include "board.cpp"
#include "movegen.cpp"

bool SEARCH::isWhite(const int POS)
{
	if (CHESS->BOARD[POS] >= 1 && CHESS->BOARD[POS] <= 6)
		return true;
	else return false;
}

void SEARCH::MINIMAX_ALPHABETA() {}

Move SEARCH::MINIMAX(GAME_TREE* TREE, int DEPTH)
{
	Move temp = { INT_MIN, INT_MIN, INT_MIN };
	GAME_TREE::Node* nd = TREE->get_ROOT();
	if (nd == nullptr) std::cout << "null";
	GET_BEST_MOVE(temp, TREE->get_ROOT(), DEPTH);

	return temp;
}

int SEARCH::GET_BEST_MOVE(Move& temp, GAME_TREE::Node* state = nullptr, int DEPTH = 5)
{
	if (DEPTH == 1) return state->data;

	int MIN_MAX_VAL = (state->isMAX) ? INT_MIN : INT_MAX;

	struct MINMAX {
		static int MAX(int data, int MIN_MAX, Move& move, Move& temp)
		{
			if (data > MIN_MAX) {
				temp = move;
				return data;
			}
			else return MIN_MAX;
		}

		static int MIN(int data, int MIN_MAX, Move& move, Move& temp)
		{
			if (data < MIN_MAX) {
				temp = move;
				return data;
			}
			else return MIN_MAX;
		}
	};

	for (auto NODE : state->lst)
	{
		if (NODE == nullptr)
			continue;
		int data = GET_BEST_MOVE(temp, NODE, DEPTH - 1);
		MIN_MAX_VAL = (state->isMAX) ? MINMAX::MAX(data, MIN_MAX_VAL, NODE->move, temp) :
			MINMAX::MIN(data, MIN_MAX_VAL, NODE->move, temp);
	}

	return MIN_MAX_VAL;
}

bool SEARCH::IS_VALID_MOVE(Move move)
{
	// ------ Make Move -------
	if (!CHESS->MAKE_MOVE(move)) return false;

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
			else {
				CHESS->UNMAKE_MOVE();
				return true;
			}
		}
	}
}

GAME_TREE* SEARCH::GAME_TREE_BUILDER(int depth)
{
	GAME_TREE* TREE = new GAME_TREE(*CHESS);
	TREE->BUILD_GAMETREE(depth);
	return TREE;
}

SEARCH::SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN)
	{
		this->CHESS = CHESS;
		this->GENERATOR = GEN;
	}

	Move SEARCH::FIND_BEST_MOVE(int DEPTH)
	{
		// 1. Build tree
		// 2. Minimax Algo

		GAME_TREE* TREE = GAME_TREE_BUILDER(DEPTH);

		Move FINAL_MOVE = MINIMAX(TREE, DEPTH);
		return FINAL_MOVE;
	}

	void SEARCH::SHOW_BEST_MOVE(int DEPTH)
	{
		std::cout << "---- Best Move predicted ----" << std::endl;
		Move move = FIND_BEST_MOVE(DEPTH);
		std::cout << move.piece << "  |  "
			<< move.pos << "  |  "
			<< move.target << std::endl;
	}

	void SEARCH::DISPLAY_SCORE()
	{
		EVALUATE eval(*CHESS);
		std::cout << "\n------------------------------------------------------" << std::endl;
		std::cout << "SCORE: " << eval.GET_EVAL() << std::endl;
		std::cout << "------------------------------------------------------" << std::endl;
	}











//SEARCH ENGINE(GET_CHESS(), GET_GENERATOR());
//
//Move FIND_BEST_MOVE(int DEPTH)
//{
//	ENGINE.FIND_BEST_MOVE(DEPTH);
//}