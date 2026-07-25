#pragma once

namespace PIECES {
	enum {
		EMPTY = 0,
		
		// white
		W_PAWN = 1,
		W_KNIGHT = 2,
		W_BISHOP = 3,
		W_ROOK = 5,
		W_QUEEN = 8,
		W_KING = 9,

		// black
		B_PAWN = -1,
		B_KNIGHT = -2,
		B_BISHOP = -3,
		B_ROOK = -5,
		B_QUEEN = -8,
		B_KING = -9
	};
}

