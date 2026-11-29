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
	GAME_TREE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() }, CHESS{ &board }, root{ nullptr } {
		EVALUATION_engine.set_board(BOARD);
	}

	Node* get_ROOT() { return this->root; }
	
	void BUILD_GAMETREE(int depth) 
	{
		BUILD(this->root, depth);
	}
	
	void BUILD(Node*& state, int depth = 5)
	{
		if (state == nullptr)
		{
			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			state = new Node(data);
			state->isMAX = (CHESS->GET_TURN()) ? true : false;
		}
		
		if (depth == 1) {
			state->data = EVALUATION_engine.GET_EVAL();
			return;
		}
		
		MOVE_GENERATOR GEN(CHESS->GET_BOARD(), CHESS->GET_CASTLE_BOOLS(), CHESS->GET_HISTORY());
		GEN.GENERATE_ALL(CHESS->GET_TURN());
		GENERATED_MOVES_BUNDLE GEN_BUNDLE = GEN.GET_GENERATED_MOVES();
		Move* MOVES = GEN_BUNDLE.MOVES;
		int size = GEN_BUNDLE.size;

		for (int i = 0; i < size; ++i)
		{
			if (!CHESS->MAKE_MOVE(MOVES[i])) {
				std::cout << "Invalid move at:\nPiece: " << MOVES[i].piece << std::endl
					<< "From: " << MOVES[i].pos << std::endl
					<< "To: " << MOVES[i].target << std::endl
					<< BOARD[MOVES[i].pos]
					<< " -> " << BOARD[MOVES[i].target] << std::endl
					<< "DEPTH: " << depth << std::endl;
				continue;
			}

			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			Node* next = new Node(data);
			state->isMAX = (CHESS->GET_TURN()) ? true : false;
			state->lst.emplace_front(next);
			next->move = MOVES[i];

			BUILD(next, depth - 1);
			CHESS->UNMAKE_MOVE();
		}
	}

private:
	Node* root;
	int* BOARD;
	CHESS_BOARD* CHESS;

	EVALUATE EVALUATION_engine;
};