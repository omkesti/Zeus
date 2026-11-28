#pragma once

#include <iostream>
#include <list>
#include "board.h"
#include "evaluate.h"
#include "movegen.h"

class GAME_TREE {
private:
	struct Node {
		std::list<Node*> lst;
		int data;

		Node(int data) : data{ data } {}
	};

public:
	GAME_TREE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() } {
		EVALUATION_engine.set_board(BOARD);
	}

	Node* get_ROOT() { return this->root; }
	
	void BUILD_GAMETREE(int depth, MOVE_GENERATOR* GENERATOR) 
	{
		BUILD(GENERATOR, depth, this->root);
	}
	
	void BUILD(MOVE_GENERATOR* GENERATOR, int depth = 5, Node* state = nullptr)
	{
		if (depth == 1) {
			state->data = EVALUATION_engine.GET_EVAL();
			return;
		}

		if (state != nullptr)
		{
			
		}
	}

private:
	Node* root = nullptr;
	int* BOARD = nullptr;

	EVALUATE EVALUATION_engine;
};