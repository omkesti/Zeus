#include <iostream>

#include "../include/movegen.h"

bool MOVE_GENERATOR::isWhite(const int POS)
{
	if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
		return true;
	else return false;
}

// Pieces
void MOVE_GENERATOR::GENERATE_ROOK(const int POS)
{
	SLIDING_CHECK(POS, 0, 4);
}

void MOVE_GENERATOR::GENERATE_BISHOP(const int POS)
{
	SLIDING_CHECK(POS, 4, 8);
}

void MOVE_GENERATOR::GENERATE_QUEEN(const int POS)
{
	SLIDING_CHECK(POS, 0, 8);
}

void MOVE_GENERATOR::GENERATE_PAWN(const int POS)
{
	// Check piece at starting position
	if (wTURN)
	{
		if (POS >= 81 && POS <= 88)
			PAWN_BLOCK_CHECK(POS, 2);
		else
			PAWN_BLOCK_CHECK(POS, 1);
	}
	else
	{
		if (POS >= 31 && POS <= 38)
			PAWN_BLOCK_CHECK(POS, 2);
		else
			PAWN_BLOCK_CHECK(POS, 1);
	}

	// Check En pesant
	CHECK_enPesant(POS);

	// Check attack
	CHECK_PAWN_ATTACK(POS);
}

void MOVE_GENERATOR::GENERATE_KNIGHT(const int POS)
{
	VERTICAL_KN(POS);
	HORIZONTAL_KN(POS);
}

void MOVE_GENERATOR::GENERATE_KING(const int POS)
{
	// castling moves
	if (*HISTORY_TRACKER > -1)
	{
		if ((wTURN) ? HISTORY[*HISTORY_TRACKER].CASTLING_RIGHTS & 0b1000 : HISTORY[*HISTORY_TRACKER].CASTLING_RIGHTS & 0b0010)
			KING_SIDE_CASTLING(POS);

		if ((wTURN) ? HISTORY[*HISTORY_TRACKER].CASTLING_RIGHTS & 0b0100 : HISTORY[*HISTORY_TRACKER].CASTLING_RIGHTS & 0b0001)
			QUEEN_SIDE_CASTLING(POS);
	}

	// Moves
	KING_MOVE_CHECK(POS, POS + DIRECTIONS[0]);
	KING_MOVE_CHECK(POS, POS + DIRECTIONS[1]);
	KING_MOVE_CHECK(POS, POS + DIRECTIONS[2]);
	KING_MOVE_CHECK(POS, POS + DIRECTIONS[3]);

	KING_MOVE_CHECK(POS, POS + (DIRECTIONS[0] + DIRECTIONS[1]));
	KING_MOVE_CHECK(POS, POS + (DIRECTIONS[0] + DIRECTIONS[3]));
	KING_MOVE_CHECK(POS, POS + (DIRECTIONS[2] + DIRECTIONS[1]));
	KING_MOVE_CHECK(POS, POS + (DIRECTIONS[2] + DIRECTIONS[3]));
}

// Sliding Pieces...
void MOVE_GENERATOR::SLIDING_CHECK(const int POS, int DIRECTIONS_START, int DIRECTIONS_END)
{
	for (int j = DIRECTIONS_START; j < DIRECTIONS_END; j++)
	{
		bool slide_end = false;
		int current_target = 0;

		while (!slide_end) {
			current_target += DIRECTIONS[j];
			if (MOVE_CHECK(POS, POS + current_target))
				slide_end = true;
		}
	}
}

// common functions
bool MOVE_GENERATOR::MOVE_CHECK(const int POS, const int to)
{
	if (BOARD[to] == PIECES::OFF)
	{
		return true;
	}
	else if (BOARD[to] == PIECES::EMPTY)
	{
		ADD_MOVE(POS, to);
		return false;
	}
	else if ((wTURN) ? isWhite(to) : !isWhite(to))
	{
		return true;
	}
	else if ((wTURN) ? !isWhite(to) : isWhite(to))
	{
		ADD_MOVE(POS, to);
		return true;
	}
	else return true;
}

void MOVE_GENERATOR::ADD_MOVE(const int from, const int to, char promo)
{
	GENERATED_MOVE_LOG[++GENERATED_MOVE_TRACKER] = { BOARD[from], from, to, promo};

	// Generated move log full condition is yet to be implemented.
}

// castling checking functions
void MOVE_GENERATOR::KING_SIDE_CASTLING(const int POS)
{
	// Check weather other pieces are not in between
	for (int i = 1; i <= 2; i++)
	{
		if (BOARD[POS + (i * DIRECTIONS[1])] != PIECES::EMPTY)
			return;
	}

	// Check weather opp piece isnt attacking
	for (int i = 0; i <= 2; i++)
	{
		if (CHECK_ATTACK(POS + (i * DIRECTIONS[1]), wTURN))
		{
			return;
		}
	}

	ADD_MOVE(POS, POS + (2 * DIRECTIONS[1]));
}

void MOVE_GENERATOR::QUEEN_SIDE_CASTLING(const int POS)
{
	// Check weather other pieces are not in between
	for (int i = 1; i <= 3; i++)
	{
		if (BOARD[POS + (i * DIRECTIONS[3])] != PIECES::EMPTY)
			return;
	}

	// Check weather opp piece isnt attacking
	for (int i = 0; i <= 2; i++)
	{
		if (CHECK_ATTACK(POS + (i * DIRECTIONS[3]), wTURN))
		{
			return;
		}
	}

	ADD_MOVE(POS, POS + (2 * DIRECTIONS[3]));
}

// King functions
void MOVE_GENERATOR::KING_MOVE_CHECK(const int to, const int POS)
{
	if (BOARD[POS] == PIECES::OFF)
	{
		return;
	}
	else if (BOARD[POS] == PIECES::EMPTY)
	{
		//if (!CHECK_ATTACK(POS))
		ADD_MOVE(to, POS);
		return;
	}
	else if ((wTURN) ? isWhite(POS) : !isWhite(POS))
	{
		return;
	}
	else if ((wTURN) ? !isWhite(POS) : isWhite(POS))
	{
		//if (!CHECK_ATTACK(POS))
		ADD_MOVE(to, POS);
		return;
	}
}

// Pawn Functions
void MOVE_GENERATOR::PAWN_BLOCK_CHECK(int POS, int steps)
{
	int dir = (wTURN) ? DIRECTIONS[0] : DIRECTIONS[2];
	for (int i = 1; i <= steps; i++)
	{
		if (BOARD[POS + (i * dir)] == PIECES::EMPTY)
		{
			// Promotion adding 4 similar pawn moves for each (Queen, Rook, Knight, Bishop)
			if ((wTURN) ? POS >= 31 && POS <= 38 : POS >= 81 && POS <= 88)
			{
				ADD_MOVE(POS, POS + (i * dir), 'q');
				ADD_MOVE(POS, POS + (i * dir), 'r');
				ADD_MOVE(POS, POS + (i * dir), 'b');
				ADD_MOVE(POS, POS + (i * dir), 'k');
			}
			else ADD_MOVE(POS, POS + (i * dir));
		}
		else
			break;
	}
}

void MOVE_GENERATOR::CHECK_PAWN_ATTACK(const int POS)
{
	int alpha = (wTURN) ? DIRECTIONS[0] + DIRECTIONS[1] : DIRECTIONS[2] + DIRECTIONS[1];
	int beta = (wTURN) ? DIRECTIONS[0] + DIRECTIONS[3] : DIRECTIONS[2] + DIRECTIONS[3];

	if (((wTURN) ? !isWhite(POS + alpha) : isWhite(POS + alpha)) &&
		BOARD[POS + alpha] != PIECES::EMPTY && BOARD[POS + alpha] != PIECES::OFF)
	{
		// Promotion adding 4 similar pawn moves for each (Queen, Rook, Knight, Bishop)
		if ((wTURN) ? POS >= 31 && POS <= 38 : POS >= 81 && POS <= 88)
		{
			ADD_MOVE(POS, POS + alpha, 'q');
			ADD_MOVE(POS, POS + alpha, 'r');
			ADD_MOVE(POS, POS + alpha, 'b');
			ADD_MOVE(POS, POS + alpha, 'k');
		}
		else ADD_MOVE(POS, POS + alpha);
	}

	if (((wTURN) ? !isWhite(POS + beta) : isWhite(POS + beta)) &&
		BOARD[POS + beta] != PIECES::EMPTY && BOARD[POS + beta] != PIECES::OFF)
	{
		// Promotion adding 4 similar pawn moves for each (Queen, Rook, Knight, Bishop)
		if ((wTURN) ? POS >= 31 && POS <= 38 : POS >= 81 && POS <= 88)
		{
			ADD_MOVE(POS, POS + beta, 'q');
			ADD_MOVE(POS, POS + beta, 'r');
			ADD_MOVE(POS, POS + beta, 'b');
			ADD_MOVE(POS, POS + beta, 'k');
		}
		else ADD_MOVE(POS, POS + beta);
	}
}

void MOVE_GENERATOR::CHECK_enPesant(const int POS)
{
	// 1. check if the piece is on the desired square
	// 2. check if opp. pawn on left/right
	// 3. check if opp. played that latest move
	// 5. kill the opp. pawn

	if (isWhite(POS))
	{
		if (POS >= 51 && POS <= 58)
		{
			CHECK_OPP_PAWN(POS);
		}
	}
	else
	{
		if (POS >= 61 && POS <= 68)
		{
			CHECK_OPP_PAWN(POS);
		}
	}
}

void MOVE_GENERATOR::CHECK_OPP_PAWN(const int POS)
{
	int left = DIRECTIONS[3];
	int right = DIRECTIONS[1];

	if ((BOARD[POS + left] == PIECES::EMPTY) &&
		(BOARD[POS + right] == PIECES::EMPTY))
		return;

	if (((wTURN) ? !isWhite(POS + left) : isWhite(POS + left)) &&
		(BOARD[POS + left] != PIECES::EMPTY && BOARD[POS + left] != PIECES::OFF))
	{
		int alpha = (wTURN) ? left + DIRECTIONS[0] : left + DIRECTIONS[2];

		if (CHECK_LAST_PAWNMOVE(POS + left))
			ADD_MOVE(POS, POS + alpha);
	}
	else if (((wTURN) ? !isWhite(POS + right) : isWhite(POS + right)) &&
		(BOARD[POS + right] != PIECES::EMPTY && BOARD[POS + right] != PIECES::OFF))
	{
		int beta = (wTURN) ? right + DIRECTIONS[0] : right + DIRECTIONS[2];

		if (CHECK_LAST_PAWNMOVE(POS + right))
			ADD_MOVE(POS, POS + beta);
	}
}

bool MOVE_GENERATOR::CHECK_LAST_PAWNMOVE(const int POS)
{
	if (*HISTORY_TRACKER > -1) {
		if (wTURN)
		{
			if ((HISTORY[*HISTORY_TRACKER].move.pos >= 31 && HISTORY[*HISTORY_TRACKER].move.pos <= 38) &&
				(HISTORY[*HISTORY_TRACKER].move.target == POS) &&
				(BOARD[POS] == PIECES::B_PAWN))
				return true;
		}
		else
		{
			if ((HISTORY[*HISTORY_TRACKER].move.pos >= 81 && HISTORY[*HISTORY_TRACKER].move.pos <= 88) &&
				(HISTORY[*HISTORY_TRACKER].move.target == POS) &&
				(BOARD[POS] == PIECES::W_PAWN))
				return true;
		}
	}
	return false;
}

// Knight functions
void MOVE_GENERATOR::VERTICAL_KN(const int POS)
{
	// Top
	int alpha = 2 * DIRECTIONS[0] + DIRECTIONS[1];
	int beta = 2 * DIRECTIONS[0] + DIRECTIONS[3];

	if (KN_MOVE_CHECK(POS + alpha))
		ADD_MOVE(POS, POS + alpha);
	if (KN_MOVE_CHECK(POS + beta))
		ADD_MOVE(POS, POS + beta);

	// Bottom
	alpha = 2 * DIRECTIONS[2] + DIRECTIONS[1];
	beta = 2 * DIRECTIONS[2] + DIRECTIONS[3];

	if (KN_MOVE_CHECK(POS + alpha))
		ADD_MOVE(POS, POS + alpha);
	if (KN_MOVE_CHECK(POS + beta))
		ADD_MOVE(POS, POS + beta);
}

void MOVE_GENERATOR::HORIZONTAL_KN(const int POS)
{
	// left
	int alpha = 2 * DIRECTIONS[3] + DIRECTIONS[0];
	int beta = 2 * DIRECTIONS[3] + DIRECTIONS[2];

	if (KN_MOVE_CHECK(POS + alpha))
		ADD_MOVE(POS, POS + alpha);
	if (KN_MOVE_CHECK(POS + beta))
		ADD_MOVE(POS, POS + beta);

	// Bottom
	alpha = 2 * DIRECTIONS[1] + DIRECTIONS[0];
	beta = 2 * DIRECTIONS[1] + DIRECTIONS[2];

	if (KN_MOVE_CHECK(POS + alpha))
		ADD_MOVE(POS, POS + alpha);
	if (KN_MOVE_CHECK(POS + beta))
		ADD_MOVE(POS, POS + beta);
}

bool MOVE_GENERATOR::KN_MOVE_CHECK(const int POS)
{
	// Empty
	if ((BOARD[POS] == PIECES::EMPTY ||
		((wTURN) ? !isWhite(POS) : isWhite(POS))) && BOARD[POS] != PIECES::OFF)
		return true;
	else return false;
}

// ---- Attack Check ----
bool MOVE_GENERATOR::CHECK_ATTACK(const int POS, bool isTurnWhite)
{
	//CHECK_QUEEN(POS);
	if (SLIDING_CHECK(POS, isTurnWhite))
		return true;
	else if (KNIGHT_CHECK(POS, isTurnWhite))
		return true;
	else if (PAWN_CHECK(POS, isTurnWhite))
		return true;
	else if (KING_CHECK(POS, isTurnWhite))
		return true;
	else return false;
}

bool MOVE_GENERATOR::SLIDING_CHECK(const int POS, bool isTurnWhite)
{
	for (int j = 0; j < 8; j++)
	{
		bool slide_end = false;
		int current_target = 0;

		while (!slide_end) {
			current_target += DIRECTIONS[j];

			if (IS_ATTACKER(POS + current_target, isTurnWhite))
			{
				if (j < 4 && CHECK_ROOK_OR_QUEEN(POS + current_target, isTurnWhite))
					return true;
				else if (j >= 4 && CHECK_BISHOP_OR_QUEEN(POS + current_target, isTurnWhite))
					return true;
				else break;
			}
			else if ((BOARD[POS + current_target] == PIECES::OFF || 
				((isTurnWhite) ? isWhite(POS + current_target) : !isWhite(POS + current_target))) && 
				BOARD[POS + current_target] != PIECES::EMPTY)
				break;
		}
	}

	return false;
}

bool MOVE_GENERATOR::KNIGHT_CHECK(const int POS, bool isTurnWhite)
{
	// Top
	int alpha = 2 * DIRECTIONS[0] + DIRECTIONS[1];
	int beta = 2 * DIRECTIONS[0] + DIRECTIONS[3];

	if ((IS_ATTACKER(POS + alpha, isTurnWhite) || IS_ATTACKER(POS + beta, isTurnWhite)) && (CHECK_KNIGHT(POS + alpha, isTurnWhite) || CHECK_KNIGHT(POS + beta, isTurnWhite)))
		return true;

	// Bottom
	alpha = 2 * DIRECTIONS[2] + DIRECTIONS[1];
	beta = 2 * DIRECTIONS[2] + DIRECTIONS[3];

	if ((IS_ATTACKER(POS + alpha, isTurnWhite) || IS_ATTACKER(POS + beta, isTurnWhite)) && (CHECK_KNIGHT(POS + alpha, isTurnWhite) || CHECK_KNIGHT(POS + beta, isTurnWhite)))
		return true;

	// left
	alpha = 2 * DIRECTIONS[3] + DIRECTIONS[0];
	beta = 2 * DIRECTIONS[3] + DIRECTIONS[2];

	if ((IS_ATTACKER(POS + alpha, isTurnWhite) || IS_ATTACKER(POS + beta, isTurnWhite)) && (CHECK_KNIGHT(POS + alpha, isTurnWhite) || CHECK_KNIGHT(POS + beta, isTurnWhite)))
		return true;

	// Bottom
	alpha = 2 * DIRECTIONS[1] + DIRECTIONS[0];
	beta = 2 * DIRECTIONS[1] + DIRECTIONS[2];

	if ((IS_ATTACKER(POS + alpha, isTurnWhite) || IS_ATTACKER(POS + beta, isTurnWhite)) && (CHECK_KNIGHT(POS + alpha, isTurnWhite) || CHECK_KNIGHT(POS + beta, isTurnWhite)))
		return true;

	return false;
}

bool MOVE_GENERATOR::PAWN_CHECK(const int POS, bool isTurnWhite)
{
	int alpha = (isTurnWhite) ? (DIRECTIONS[0] + DIRECTIONS[1]) : (DIRECTIONS[2] + DIRECTIONS[1]);
	int beta = (isTurnWhite) ? (DIRECTIONS[0] + DIRECTIONS[3]) : (DIRECTIONS[2] + DIRECTIONS[3]);

	if ((IS_ATTACKER(POS + alpha, isTurnWhite) && CHECK_IFPAWN(POS + alpha, isTurnWhite)) ||
		(IS_ATTACKER(POS + beta, isTurnWhite) && CHECK_IFPAWN(POS + beta, isTurnWhite)))
		return true;
	else return false;
}

bool MOVE_GENERATOR::KING_CHECK(const int POS, bool isTurnWhite)
{
	if ((IS_ATTACKER(POS + DIRECTIONS[0], isTurnWhite) && CHECK_KING(POS + DIRECTIONS[0], isTurnWhite)) ||
		(IS_ATTACKER(POS + DIRECTIONS[1], isTurnWhite) && CHECK_KING(POS + DIRECTIONS[1], isTurnWhite)) ||
		(IS_ATTACKER(POS + DIRECTIONS[2], isTurnWhite) && CHECK_KING(POS + DIRECTIONS[2], isTurnWhite)) ||
		(IS_ATTACKER(POS + DIRECTIONS[3], isTurnWhite) && CHECK_KING(POS + DIRECTIONS[3], isTurnWhite)) ||
		(IS_ATTACKER(POS + (DIRECTIONS[0] + DIRECTIONS[1]), isTurnWhite) && CHECK_KING(POS + (DIRECTIONS[0] + DIRECTIONS[1]), isTurnWhite)) ||
		(IS_ATTACKER(POS + (DIRECTIONS[0] + DIRECTIONS[3]), isTurnWhite) && CHECK_KING(POS + (DIRECTIONS[0] + DIRECTIONS[3]), isTurnWhite)) ||
		(IS_ATTACKER(POS + (DIRECTIONS[2] + DIRECTIONS[1]), isTurnWhite) && CHECK_KING(POS + (DIRECTIONS[2] + DIRECTIONS[1]), isTurnWhite)) ||
		(IS_ATTACKER(POS + (DIRECTIONS[2] + DIRECTIONS[3]), isTurnWhite) && CHECK_KING(POS + (DIRECTIONS[2] + DIRECTIONS[3]), isTurnWhite)))
		return true;
	else return false;
}
// ----------------------

// Piece checks
bool MOVE_GENERATOR::CHECK_ROOK_OR_QUEEN(int target, bool isTurnWhite)
{
	if ((isTurnWhite) ? ((BOARD[target] == PIECES::B_QUEEN) || (BOARD[target] == PIECES::B_ROOK)) : ((BOARD[target] == PIECES::W_QUEEN) || (BOARD[target] == PIECES::W_ROOK)))
		return true;
	else return false;
}

bool MOVE_GENERATOR::CHECK_BISHOP_OR_QUEEN(int target, bool isTurnWhite)
{
	if ((isTurnWhite) ? ((BOARD[target] == PIECES::B_QUEEN) || (BOARD[target] == PIECES::B_BISHOP)) : ((BOARD[target] == PIECES::W_QUEEN) || (BOARD[target] == PIECES::W_BISHOP)))
		return true;
	else return false;
}

bool MOVE_GENERATOR::CHECK_IFPAWN(int target, bool isTurnWhite)
{
	if ((isTurnWhite) ? (BOARD[target] == PIECES::B_PAWN) : (BOARD[target] == PIECES::W_PAWN))
		return true;
	else return false;
}

bool MOVE_GENERATOR::CHECK_KING(int target, bool isTurnWhite)
{
	if ((isTurnWhite) ? (BOARD[target] == PIECES::B_KING) : (BOARD[target] == PIECES::W_KING))
		return true;
	else return false;
}

bool MOVE_GENERATOR::CHECK_KNIGHT(int target, bool isTurnWhite)
{
	if (BOARD[target] == ((isTurnWhite) ? PIECES::B_KNIGHT : PIECES::W_KNIGHT)) return true;
	else return false;
}

// common attack check functions
bool MOVE_GENERATOR::IS_ATTACKER(const int target, bool isTurnWhite)
{
	if (BOARD[target] == PIECES::OFF)
		return false;
	else if (BOARD[target] == PIECES::EMPTY)
		return false;
	else if ((isTurnWhite) ? !isWhite(target) : isWhite(target))
		return true;
	else return false;
}

MOVE_GENERATOR::MOVE_GENERATOR() {}

MOVE_GENERATOR::MOVE_GENERATOR(const int* board,
		HISTORY_BUNDLE* HISTORY_pack)
	{
		BOARD = board;

		HISTORY = HISTORY_pack->HISTORY;
		HISTORY_TRACKER = HISTORY_pack->HISTORY_Tracker;
	}

void MOVE_GENERATOR::GENERATE_ALL(const bool TURN, int castlingRights)
	{
		// TURN holds bool value
		// TURN = 1 ----- White move
		// TURN = 0 ----- Black move

		wTURN = TURN;
		CASTLING_RIGHTS = castlingRights;

		// Empty the move store
		GENERATED_MOVE_TRACKER = -1;

		for (int POS = 21; POS < 99; POS++)
		{
			if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;
			if (TURN)
			{
				switch (BOARD[POS])
				{
				case PIECES::W_PAWN: GENERATE_PAWN(POS);
					break;
				case PIECES::W_KNIGHT: GENERATE_KNIGHT(POS);
					break;
				case PIECES::W_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::W_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::W_QUEEN: GENERATE_QUEEN(POS);
					break;
				case PIECES::W_KING: GENERATE_KING(POS);
					break;
				}
			}
			else
			{
				switch (BOARD[POS])
				{
				case PIECES::B_PAWN: GENERATE_PAWN(POS);
					break;
				case PIECES::B_KNIGHT: GENERATE_KNIGHT(POS);
					break;
				case PIECES::B_BISHOP: GENERATE_BISHOP(POS);
					break;
				case PIECES::B_ROOK: GENERATE_ROOK(POS);
					break;
				case PIECES::B_QUEEN: GENERATE_QUEEN(POS);
					break;
				case PIECES::B_KING: GENERATE_KING(POS);
					break;
				}
			}
		}
	}

void MOVE_GENERATOR::SHOW_GENERATED_MOVES()
	{
		std::cout << "\n---- Move Gen Log ----";
		std::cout << "\nPiece - From - To\n";
		for (int i = 0; i <= GENERATED_MOVE_TRACKER; i++)
		{
			std::cout << GENERATED_MOVE_LOG[i].piece << "  |  " <<
				GENERATED_MOVE_LOG[i].pos << "  |  " <<
				GENERATED_MOVE_LOG[i].target << std::endl;
		}
	}

GENERATED_MOVES_BUNDLE MOVE_GENERATOR::GET_GENERATED_MOVES() {
		return { GENERATED_MOVE_LOG, GENERATED_MOVE_TRACKER + 1 };
	}


