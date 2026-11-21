#pragma once

#include <iostream>
#include <list>
#include "board.h"

class GAME_TREE {
private:
	struct Node {
		std::list<Node> lst;
		int data;

		Node(int data) : data{ data } {}
	};

public:
	GAME_TREE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() } {}
	
private:
	Node* root;
	int* BOARD = nullptr;
};