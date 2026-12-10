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

SEARCH::SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN)
	{
		this->CHESS = CHESS;
		this->GENERATOR = GEN;
		Evaluation.set_board(CHESS->GET_BOARD());
	}

Move SEARCH::FIND_BEST_MOVE(int DEPTH)
{
	Move FINAL_MOVE = BEST_MOVE(DEPTH);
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
		
		int score;
		if (depth != 0)
		{
			score = Minimax(bestMove, depth - 1, maxDepth);

			if ((isMax) ? (score > bestScore) : (score < bestScore))
			{
				bestScore = score;
				if (depth == maxDepth) bestMove = move;
			}
		}

		CHESS->UNMAKE_MOVE();
	}

	if (!hasLegalMoves)
	{
		int KING_POS = isMax ? CHESS->getWhiteKingPOS() : CHESS->getBlackKingPOS();
		if (KING_POS != -1 && GEN.CHECK_ATTACK(KING_POS, isMax))
			return isMax ? -(100000 + depth) : (100000 + depth);
		return 0;
	}

	if (depth == 0) return Evaluation.GET_EVAL(*GENERATOR, *CHESS);
	else return bestScore;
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
		std::cout << "\n+------------------+" << std::endl;
		std::cout << "| SCORE: " << eval.GET_EVAL(*GENERATOR, *CHESS) << std::endl;
		std::cout << "+------------------+" << std::endl;
	}

