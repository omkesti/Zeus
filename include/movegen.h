#pragma once

// BUILT in
#include <iostream>

// DEFINED
#include "types.h"

class MOVE_GENERATOR {
	friend class SEARCH;
private:
	const int*			BOARD;
	bool				wTURN = true;

	Move				GENERATED_MOVE_LOG[256];
	int					GENERATED_MOVE_TRACKER = -1;

	const BoardState*	HISTORY;
	const int*			HISTORY_TRACKER;

	int					DIRECTIONS[8] = { -10, 1, 10, -1, -11, -9, 11, 9 };

	int					CASTLING_RIGHTS : 4 = 0b1111;

	bool isWhite(const int POS);

	// Pieces
	void GENERATE_ROOK(const int POS);

	void GENERATE_BISHOP(const int POS);

	void GENERATE_QUEEN(const int POS);

	void GENERATE_PAWN(const int POS);

	void GENERATE_KNIGHT(const int POS);

	void GENERATE_KING(const int POS);

	// Sliding Pieces...
	void SLIDING_CHECK(const int POS, int DIRECTIONS_START, int DIRECTIONS_END);
	
	// common functions
	bool MOVE_CHECK(const int to, const int POS);

	void ADD_MOVE(const int from, const int to, char promo = '\0');

	// castling checking functions
	void KING_SIDE_CASTLING(const int POS);

	void QUEEN_SIDE_CASTLING(const int POS);

	// King functions
	void KING_MOVE_CHECK(const int to, const int POS);

	// Pawn Functions
	void PAWN_BLOCK_CHECK(int POS, int steps);

	void CHECK_PAWN_ATTACK(const int POS);

	void CHECK_enPesant(const int POS);

	void CHECK_OPP_PAWN(const int POS);

	bool CHECK_LAST_PAWNMOVE(const int POS);

	// Knight functions
	void VERTICAL_KN(const int POS);

	void HORIZONTAL_KN(const int POS);

	bool KN_MOVE_CHECK(const int POS);

	// ---- Attack Check ----
	bool SLIDING_CHECK(const int POS, bool isTurnWhite);

	bool KNIGHT_CHECK(const int POS, bool isTurnWhite);

	bool PAWN_CHECK(const int POS, bool isTurnWhite);

	bool KING_CHECK(const int POS, bool isTurnWhite);
	// ----------------------

	// Piece checks
	bool CHECK_ROOK_OR_QUEEN(int target, bool isTurnWhite);

	bool CHECK_BISHOP_OR_QUEEN(int target, bool isTurnWhite);

	bool CHECK_IFPAWN(int target, bool isTurnWhite);

	bool CHECK_KING(int target, bool isTurnWhite);

	bool CHECK_KNIGHT(int target, bool isTurnWhite);

	// common attack check functions
	bool IS_ATTACKER(const int target, bool isTurnWhite);

public:
	MOVE_GENERATOR();

	MOVE_GENERATOR(const int* board,
		HISTORY_BUNDLE* HISTORY_pack);

	void GENERATE_ALL(const bool TURN, int castlingRights);

	void SHOW_GENERATED_MOVES();

	bool CHECK_ATTACK(const int POS, bool isWhiteTurn);

	GENERATED_MOVES_BUNDLE GET_GENERATED_MOVES();
};