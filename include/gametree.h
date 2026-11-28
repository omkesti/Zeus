#pragma once

#include <iostream>
#include <list>
#include <climits>

#include "board.h"
#include "evaluate.h"
#include "movegen.h"

class GAME_TREE {
public:
	struct Node {
		std::list<Node*> lst;
		Move move;
		int data;
		bool isMAX;

		Node(int data) : data{ data } {}
	};

public:
	GAME_TREE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() }, CHESS{ &board } {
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

		if (state == nullptr)
		{
			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			Node* curr = new Node(data);
			state = curr;
		}
		
		GENERATOR->GENERATE_ALL(CHESS->GET_TURN());
		GENERATED_MOVES_BUNDLE GEN_BUNDLE = GENERATOR->GET_GENERATED_MOVES();
		Move* MOVES = GEN_BUNDLE.MOVES;
		int size = GEN_BUNDLE.size;

		for (int i = 0; i < size; ++i)
		{
			state->isMAX = (CHESS->GET_TURN()) ? true : false;
			CHESS->MAKE_MOVE(MOVES[i]);

			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			Node* next = new Node(data);
			state->lst.emplace_front(next);
			next->move = MOVES[i];

			BUILD(GENERATOR, depth - 1, next);
			CHESS->UNMAKE_MOVE();
		}

	}

private:
	Node* root = nullptr;
	int* BOARD = nullptr;
	CHESS_BOARD* CHESS;

	EVALUATE EVALUATION_engine;
};