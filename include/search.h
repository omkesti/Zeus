#pragma once

// BUILT-IN
#include <iostream>
#include <climits>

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
	bool isWhite(const int POS);

	void MINIMAX_ALPHABETA();

	Move MINIMAX(GAME_TREE* TREE, int DEPTH);

	int GET_BEST_MOVE(Move& temp, GAME_TREE::Node* state = nullptr, int DEPTH = 5);

	bool IS_VALID_MOVE(Move move);

	GAME_TREE* GAME_TREE_BUILDER(int depth);

public:
	SEARCH(CHESS_BOARD* CHESS, MOVE_GENERATOR* GEN);

	Move FIND_BEST_MOVE(int DEPTH);

	void SHOW_BEST_MOVE(int DEPTH);

	void DISPLAY_SCORE();
};