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

	bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR)
	{
		//// ------ Make Move -------
		//if (!CHESS->MAKE_MOVE(move)) return false;

		// ------ Check if the King is left under attack -------
		int KING = (!CHESS->GET_TURN()) ? PIECES::W_KING : PIECES::B_KING;
		int* BOARD = CHESS->GET_BOARD();
		
		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;

			if (BOARD[POS] == KING)
			{
				// Illegal move (KING left under check)
				if (GENERATOR->CHECK_ATTACK(POS, !CHESS->GET_TURN()))
					return false;
				else
					return true;
			}
		}

		return false;
	}

public:
	GAME_TREE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() }, CHESS{ &board }, root{ nullptr } {
		EVALUATION_engine.set_board(BOARD);
	}

	~GAME_TREE()
	{
		DESTROY_GAMETREE(root);
		root = nullptr;
	}

	void clear()
	{
		DESTROY_GAMETREE(root);
		root = nullptr;
	}
	
	void DESTROY_GAMETREE(Node* node)
	{
		if (node == nullptr) return;
		
		for (auto curr : node->lst)
		{
			DESTROY_GAMETREE(curr);
			delete curr;
		}
	}

	Node* get_ROOT() { return this->root; }
	
	void BUILD_GAMETREE(int depth) 
	{
		BUILD(this->root, depth);
	}
	
	void BUILD(Node*& state, int depth)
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
		
		MOVE_GENERATOR GEN(CHESS->GET_BOARD(), CHESS->GET_HISTORY());
		GEN.GENERATE_ALL(CHESS->GET_TURN());
		GENERATED_MOVES_BUNDLE GEN_BUNDLE = GEN.GET_GENERATED_MOVES();
		Move* MOVES = GEN_BUNDLE.MOVES;
		int size = GEN_BUNDLE.size;

		for (int i = 0; i < size; ++i)
		{
			if (!CHESS->MAKE_MOVE(MOVES[i])) {
				//std::cout << "Invalid move at:\nPiece: " << MOVES[i].piece << std::endl
				//	<< "From: " << MOVES[i].pos << std::endl
				//	<< "To: " << MOVES[i].target << std::endl
				//	<< BOARD[MOVES[i].pos]
				//	<< " -> " << BOARD[MOVES[i].target] << std::endl
				//	<< "DEPTH: " << depth << std::endl;
				continue;
			}

			if (!IS_VALID_MOVE(MOVES[i], &GEN))
			{
				CHESS->UNMAKE_MOVE();
				continue;
			}

			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			Node* next = new Node(data);
			next->isMAX = (CHESS->GET_TURN()) ? true : false;
			next->move = MOVES[i];
			state->lst.emplace_front(next);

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