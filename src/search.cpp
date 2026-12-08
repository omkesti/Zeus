#include <iostream>

#include "../include/search.h"
#include "../include/gametree.h"

bool SEARCH::isWhite(const int POS)
{
	if (CHESS->BOARD[POS] >= 1 && CHESS->BOARD[POS] <= 6)
		return true;
	else return false;
}

bool SEARCH::IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR)
{
	// ------ Check if the King is left under attack -------
	int KING_POS = ((!CHESS->GET_TURN()) ? CHESS->getWhiteKingPOS() : CHESS->getBlackKingPOS());

	if (KING_POS != -1)
	{
		// Illegal move (KING left under check)
		if (GENERATOR->CHECK_ATTACK(KING_POS, !CHESS->GET_TURN()))
			return false;
		else
			return true;
	}

	return false;
}

void SEARCH::MINIMAX_ALPHABETA() {}

Move SEARCH::MINIMAX(GAME_TREE* TREE, int DEPTH)
{
	Move temp = { INT_MIN, INT_MIN, INT_MIN, '\0'};
	GET_BEST_MOVE(temp, TREE->get_ROOT(), DEPTH, DEPTH);
	return temp;
}

int SEARCH::GET_BEST_MOVE(Move& temp, GAME_TREE::Node* state, int DEPTH, int max_DEPTH)
{
	if (DEPTH == 1 || state->lst.empty()) return state->data;

	int MIN_MAX_VAL = (state->isMAX) ? INT_MIN : INT_MAX;

	struct MINMAX {
		static int MAX(int data, int MIN_MAX, Move& move, Move& temp, int DEPTH, int max_DEPTH)
		{
			if (data >= MIN_MAX) {
				if (DEPTH == max_DEPTH) temp = move;
				return data;
			}
			else return MIN_MAX;
		}

		static int MIN(int data, int MIN_MAX, Move& move, Move& temp, int DEPTH, int max_DEPTH)
		{
			if (data <= MIN_MAX) {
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
		Evaluation.set_board(CHESS->GET_BOARD());
	}

Move SEARCH::FIND_BEST_MOVE(int DEPTH)
{
	// 1. Build tree
	// 2. Minimax Algo

	//GAME_TREE* TREE = GAME_TREE_BUILDER(DEPTH + 1);

	//Move FINAL_MOVE = MINIMAX(TREE, DEPTH + 1);

	//TREE->clear();
	//return FINAL_MOVE;


	Move FINAL_MOVE = BEST_MOVE(DEPTH + 1);
	return FINAL_MOVE;
}

Move SEARCH::BEST_MOVE(int depth)
{
	Move bestMove = { INT_MIN, INT_MIN, INT_MIN, '\0' };

	Minimax(bestMove, depth, depth);
	return bestMove;
}

int SEARCH::Minimax(Move& bestMove, int depth, int maxDepth)
{
	if (depth == 1) {
		return Evaluation.GET_EVAL();
	}
	
	int bestScore = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
	bool isMax = CHESS->GET_TURN();
	
	MOVE_GENERATOR GEN(CHESS->GET_BOARD(), CHESS->GET_HISTORY());
	GEN.GENERATE_ALL(isMax, CHESS->GET_CASTLING_RIGHTS());
	GENERATED_MOVES_BUNDLE GEN_BUNDLE = GEN.GET_GENERATED_MOVES();
	Move* MOVES = GEN_BUNDLE.MOVES;
	int size = GEN_BUNDLE.size;

	bool hasLegalMoves = false;

	for (int i = 0; i < size; ++i)
	{
		Move move = MOVES[i];

		if (!CHESS->MAKE_MOVE(move)) {
			continue;
		}

		if (!IS_VALID_MOVE(move, &GEN))
		{
			CHESS->UNMAKE_MOVE();
			continue;
		}

		hasLegalMoves = true;
		
		int score = Minimax(bestMove, depth - 1, maxDepth);
		CHESS->UNMAKE_MOVE();

		if ((isMax) ? (score >= bestScore) : (score <= bestScore))
		{
			bestScore = score;
			if (depth == maxDepth) bestMove = move;
		}
	}

	if (!hasLegalMoves)
	{
		int KING_POS = ((CHESS->GET_TURN()) ? CHESS->getWhiteKingPOS() : CHESS->getBlackKingPOS());
		if (KING_POS != -1) {
			if (GEN.CHECK_ATTACK(KING_POS, isMax)) // checkmate
			{
				constexpr int Checkmate_score = 100000;
				bestScore = (CHESS->GET_TURN()) ? -(Checkmate_score + depth) : (Checkmate_score + depth);
			}
			else { // stalemate
				bestScore = 0;
			}
		}
	}

	return bestScore;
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

