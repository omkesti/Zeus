#include <iostream>

#include "../include/search.h"
#include "../include/gametree.h"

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
	GET_BEST_MOVE(temp, TREE->get_ROOT(), DEPTH, DEPTH);
	return temp;
}

int SEARCH::GET_BEST_MOVE(Move& temp, GAME_TREE::Node* state, int DEPTH, int max_DEPTH)
{
	if (DEPTH == 1) return state->data;

	int MIN_MAX_VAL = (state->isMAX) ? INT_MIN : INT_MAX;

	struct MINMAX {
		static int MAX(int data, int MIN_MAX, Move& move, Move& temp, int DEPTH, int max_DEPTH)
		{
			if (data > MIN_MAX) {
				if (DEPTH == max_DEPTH) temp = move;
				return data;
			}
			else return MIN_MAX;
		}

		static int MIN(int data, int MIN_MAX, Move& move, Move& temp, int DEPTH, int max_DEPTH)
		{
			if (data < MIN_MAX) {
				if (DEPTH == max_DEPTH) temp = move;
				return data;
			}
			else return MIN_MAX;
		}
	};

	for (auto NODE : state->lst)
	{
		if (NODE == nullptr)
			continue;
		int data = GET_BEST_MOVE(temp, NODE, DEPTH - 1, max_DEPTH);
		MIN_MAX_VAL = (state->isMAX) ? MINMAX::MAX(data, MIN_MAX_VAL, NODE->move, temp, DEPTH, max_DEPTH) :
			MINMAX::MIN(data, MIN_MAX_VAL, NODE->move, temp, DEPTH, max_DEPTH);
	}

	return MIN_MAX_VAL;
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

		GAME_TREE* TREE = GAME_TREE_BUILDER(DEPTH + 1);

		Move FINAL_MOVE = MINIMAX(TREE, DEPTH + 1);

		TREE->clear();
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