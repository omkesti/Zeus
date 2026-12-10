#pragma once

namespace PIECES {
	enum {
		EMPTY = 0,
		OFF = -1,
		
		// white
		W_PAWN = 1,
		W_KNIGHT = 2,
		W_BISHOP = 3,
		W_ROOK = 4,
		W_QUEEN = 5,
		W_KING = 6,

		// black
		B_PAWN = 7,
		B_KNIGHT = 8,
		B_BISHOP = 9,
		B_ROOK = 10,
		B_QUEEN = 11,
		B_KING = 12
	};
}

namespace POS {
	enum {
		A1 = 91, A2 = 81, A3 = 71, A4 = 61, A5 = 51, A6 = 41, A7 = 31, A8 = 21,
		B1 = 92, B2 = 82, B3 = 72, B4 = 62, B5 = 52, B6 = 42, B7 = 32, B8 = 22,
		C1 = 93, C2 = 83, C3 = 73, C4 = 63, C5 = 53, C6 = 43, C7 = 33, C8 = 23,
		D1 = 94, D2 = 84, D3 = 74, D4 = 64, D5 = 54, D6 = 44, D7 = 34, D8 = 24,
		E1 = 95, E2 = 85, E3 = 75, E4 = 65, E5 = 55, E6 = 45, E7 = 35, E8 = 25,
		F1 = 96, F2 = 86, F3 = 76, F4 = 66, F5 = 56, F6 = 46, F7 = 36, F8 = 26,
		G1 = 97, G2 = 87, G3 = 77, G4 = 67, G5 = 57, G6 = 47, G7 = 37, G8 = 27,
		H1 = 98, H2 = 88, H3 = 78, H4 = 68, H5 = 58, H6 = 48, H7 = 38, H8 = 28,
	};
}

namespace MATERIAL {
	enum {
		PAWN = 100,
		KNIGHT = 300,
		BISHOP = 300,
		ROOK = 500,
		QUEEN = 900,
		KING = 10000
	};
}

struct Move {
	int		piece;
	int		pos;
	int		target;
	char	promo = '\0';
};

struct BoardState {
	Move			move;
	int				PIECE_CAPTURED;
	unsigned int	CASTLING_RIGHTS : 4;
	int				en_Pessant_SQUARE = -1;
};

struct HISTORY_BUNDLE {
	BoardState*		HISTORY;
	int*			HISTORY_Tracker;
};

struct GENERATED_MOVES_BUNDLE {
	Move* MOVES;
	int size;
};

struct CAPTURED_MATERIAL_LOG {
	int		PIECE;
	int		MOVE_NUM;
	int		target;
};

struct CASTLING_BOOLS_LOG {
	int		MOVE_NUM;
	int		BOOLS_CHANGED[2];
	int		TRACKER = -1;
};

struct Node {
	int data;

	Node* left;
	Node* right;

	Node(int data) {
		this->data = data;
		left = nullptr;
		right = nullptr;
	}
};

const int	CASTLING_MASKS[120] = {
	// 0 - 19 (Off-board)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 20 - 29 (Rank 8: Black pieces start here)
	// index 21(A8) = 14, index 25(E8) = 12, index 28(H8) = 13
	15, 14, 15, 15, 15, 12, 15, 15, 13, 15,

	// 30 - 39 (Rank 7)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 40 - 49 (Rank 6)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 50 - 59 (Rank 5)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 60 - 69 (Rank 4)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 70 - 79 (Rank 3)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 80 - 89 (Rank 2)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,

	// 90 - 99 (Rank 1: White pieces start here)
	// index 91(A1) = 11, index 95(E1) = 3, index 98(H1) = 7
	15, 11, 15, 15, 15,  3, 15, 15,  7, 15,

	// 100 - 119 (Off-board)
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
	15, 15, 15, 15, 15, 15, 15, 15, 15, 15
};

const int	PIECE_SQUARE_TABLE[64] = {
	-50,-40,-30,-30,-30,-30,-40,-50,
	-40,-20,  0,  0,  0,  0,-20,-40,
	-30,  0, 10, 15, 15, 10,  0,-30,
	-30,  5, 15, 20, 20, 15,  5,-30,
	-30,  0, 15, 20, 20, 15,  0,-30,
	-30,  5, 10, 15, 15, 10,  5,-30,
	-40,-20,  0,  5,  5,  0,-20,-40,
	-50,-40,-30,-30,-30,-30,-40,-50
};