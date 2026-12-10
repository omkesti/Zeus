#include <iostream>

#include "../include/evaluate.h"

EVALUATE::EVALUATE(CHESS_BOARD& board) : BOARD{ board.GET_BOARD() } {}

EVALUATE::EVALUATE() {};

int EVALUATE::converter_120to64(int idx)
{
	idx = idx - 20;
	int shift = idx / 10;
	return idx - (shift * 2 + 1);
}

bool EVALUATE::isWhite(int POS)
{
	if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
		return true;
	else return false;
}

void EVALUATE::set_board(int* board) {
	BOARD = board;
}

EVALUATE::EVALUATE(EVALUATE&& eval)
	: score{ std::move(eval.score) }, BOARD{ eval.BOARD } {
	eval.score = 0;
	eval.BOARD = nullptr;
}

int EVALUATE::MATERIAL_EVALUATION()
{
	int SCORE = 0;

	for (int POS = 21; POS < 99; POS++)
	{
		if (BOARD[POS] == PIECES::EMPTY ||
			BOARD[POS] == PIECES::OFF)
			continue;

		switch (BOARD[POS])
		{
		case PIECES::W_PAWN: SCORE += MATERIAL::PAWN;
			break;
		case PIECES::W_KNIGHT: SCORE += MATERIAL::KNIGHT;
			break;
		case PIECES::W_BISHOP: SCORE += MATERIAL::BISHOP;
			break;
		case PIECES::W_ROOK: SCORE += MATERIAL::ROOK;
			break;
		case PIECES::W_QUEEN: SCORE += MATERIAL::QUEEN;
			break;
		case PIECES::W_KING: SCORE += MATERIAL::KING;
			break;
		case PIECES::B_PAWN: SCORE -= MATERIAL::PAWN;
			break;
		case PIECES::B_KNIGHT: SCORE -= MATERIAL::KNIGHT;
			break;
		case PIECES::B_BISHOP: SCORE -= MATERIAL::BISHOP;
			break;
		case PIECES::B_ROOK: SCORE -= MATERIAL::ROOK;
			break;
		case PIECES::B_QUEEN: SCORE -= MATERIAL::QUEEN;
			break;
		case PIECES::B_KING: SCORE -= MATERIAL::KING;
			break;
		}
	}

	return SCORE;
}

int EVALUATE::ActivePieceEvaluation(MOVE_GENERATOR & Generator, CHESS_BOARD & Chess)
{
	const int scoringParam = 5;
	int SCORE = 0;

	//Generator.GENERATE_ALL(true, Chess.GET_CASTLING_RIGHTS());
	//GENERATED_MOVES_BUNDLE GEN_BUNDLE = Generator.GET_GENERATED_MOVES();
	//int whiteSideScore = GEN_BUNDLE.size * scoringParam;

	//Generator.GENERATE_ALL(false, Chess.GET_CASTLING_RIGHTS());
	//GEN_BUNDLE = Generator.GET_GENERATED_MOVES();
	//int blackSideScore = -(GEN_BUNDLE.size * scoringParam);

	//SCORE += blackSideScore + whiteSideScore;

	for (int i = 0; i < 120; i++)
	{
		if (BOARD[i] == PIECES::EMPTY || BOARD[i] == PIECES::OFF) continue;

		int POS = converter_120to64(i);
		POS = (isWhite(i)) ? POS : (POS ^ 56);

		(isWhite(i)) ? SCORE += PIECE_SQUARE_TABLE[POS] : SCORE -= PIECE_SQUARE_TABLE[POS];
		
		//switch (BOARD[i])
		//{
		//case PIECES::W_PAWN: SCORE
		//	break;
		//case PIECES::W_KNIGHT: GENERATE_KNIGHT(POS);
		//	break;
		//case PIECES::W_BISHOP: GENERATE_BISHOP(POS);
		//	break;
		//case PIECES::W_ROOK: GENERATE_ROOK(POS);
		//	break;
		//case PIECES::W_QUEEN: GENERATE_QUEEN(POS);
		//	break;
		//case PIECES::W_KING: GENERATE_KING(POS);
		//	break;

		//case PIECES::B_PAWN: GENERATE_PAWN(POS);
		//	break;
		//case PIECES::B_KNIGHT: GENERATE_KNIGHT(POS);
		//	break;
		//case PIECES::B_BISHOP: GENERATE_BISHOP(POS);
		//	break;
		//case PIECES::B_ROOK: GENERATE_ROOK(POS);
		//	break;
		//case PIECES::B_QUEEN: GENERATE_QUEEN(POS);
		//	break;
		//case PIECES::B_KING: GENERATE_KING(POS);
		//	break;
		//}
	}

	return SCORE;
}

int EVALUATE::GET_EVAL(MOVE_GENERATOR & Generator, CHESS_BOARD & Chess)
{
	int SCORE = 0;

	SCORE += MATERIAL_EVALUATION();
	SCORE += ActivePieceEvaluation(Generator, Chess);

	return SCORE;
}