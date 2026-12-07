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
		// ------ Check if the King is left under attack -------
		//int KING_POS = CHESS->findKing(!CHESS->GET_TURN());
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
		char PROMOTIONS[4] = { 'q', 'r', 'b', 'k' };
		BUILD(this->root, depth, PROMOTIONS);
	}
	
	void BUILD(Node*& state, int depth, char* PROMOTIONS)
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

		//int PROM_tracker = 0;

		for (int i = 0; i < size; ++i)
		{
			Move move = MOVES[i];
			//if ((move.piece == ((CHESS->GET_TURN()) ? PIECES::W_PAWN : PIECES::B_PAWN)) && 
			//	((CHESS->GET_TURN()) ?
			//	(move.pos >= 31 && move.pos <= 38 && move.target >= 21 && move.target <= 28) :
			//	(move.pos >= 81 && move.pos <= 88 && move.target >= 91 && move.target <= 98)))
			//{
			//	if (!CHESS->MAKE_MOVE(move, PROMOTIONS[PROM_tracker])) {
			//		continue;
			//	}
			//	PROM_tracker = (PROM_tracker + 1) % 4;
			//}
			//else {
			//	if (!CHESS->MAKE_MOVE(move)) {
			//		continue;
			//	}
			//}

			if (!CHESS->MAKE_MOVE(move)) {
				continue;
			}

			if (!IS_VALID_MOVE(move, &GEN))
			{
				CHESS->UNMAKE_MOVE();
				continue;
			}

			int data = (CHESS->GET_TURN()) ? INT_MIN : INT_MAX;
			Node* next = new Node(data);
			next->isMAX = (CHESS->GET_TURN()) ? true : false;
			next->move = move;
			state->lst.emplace_front(next);

			BUILD(next, depth - 1, PROMOTIONS);
			CHESS->UNMAKE_MOVE();
		}

		// Empty lst handling...
		if (state->lst.empty())
		{
			int KING_POS = ((CHESS->GET_TURN()) ? CHESS->getWhiteKingPOS() : CHESS->getBlackKingPOS());
			if (KING_POS != -1) { 
				if (GEN.CHECK_ATTACK(KING_POS, CHESS->GET_TURN())) // checkmate
				{
					constexpr int Checkmate_score = 100000;
					state->data = (CHESS->GET_TURN()) ? -(Checkmate_score + depth) : (Checkmate_score + depth);
				}
				else { // stalemate
					state->data = 0;
				}
			}
		}
	}

private:
	Node* root;
	int* BOARD;
	CHESS_BOARD* CHESS;

	EVALUATE EVALUATION_engine;
};