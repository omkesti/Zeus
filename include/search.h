#pragma once

// BUILT-IN
#include <iostream>
#include <climits>

// TYPES
#include "types.h"
#include "board.h"
#include "movegen.h"
#include "evaluate.h"
//#include "gametree.h"

class SEARCH {
private:
	CHESS_BOARD*		CHESS;
	MOVE_GENERATOR*		GENERATOR;
	EVALUATE Evaluation;

	// ------------- Methods ------------
	bool isWhite(const int POS);

	bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR);

	void MINIMAX_ALPHABETA();

	//Move MINIMAX(GAME_TREE* TREE, int DEPTH);

	Move BEST_MOVE(int depth);

	int Minimax(Move& move, int depth, int maxDepth);
	
	//int GET_BEST_MOVE(Move& temp, GAME_TREE::Node* state = nullptr, int DEPTH = 5, int max_DEPTH = 5);

	//GAME_TREE* GAME_TREE_BUILDER(int depth);

public:
	SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN);

	Move FIND_BEST_MOVE(int DEPTH);

	void SHOW_BEST_MOVE(int DEPTH);

	void DISPLAY_SCORE();

	Move Minimax();
};