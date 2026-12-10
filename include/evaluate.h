#pragma once

#include <iostream>
#include "board.h"
#include "../include/movegen.h"

class EVALUATE {
private:
	int score = 0;
	int *BOARD = nullptr;

	bool isWhite(int POS);
	
	int converter_120to64(int idx);

	int MATERIAL_EVALUATION();

	int ActivePieceEvaluation(MOVE_GENERATOR& Generator, CHESS_BOARD& Chess);

public:
	EVALUATE(CHESS_BOARD& board);

	EVALUATE();

	void set_board(int* board);

	EVALUATE(EVALUATE&& eval);

	int GET_EVAL(MOVE_GENERATOR & Generator, CHESS_BOARD & Chess);
};