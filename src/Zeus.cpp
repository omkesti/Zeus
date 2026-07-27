// pre-defined
#include <iostream>
#include <string>
#include <vector>

// chess
#include "../include/types.h"
#include "../include/board.h"
#include "../include/movegen.h"

using namespace std;

int main() 
{
	CHESS_BOARD CHESS;
	MOVE_GENERATOR GEN;
	CHESS.SHOW_BOARD();
	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());

	CHESS.MAKE_MOVE({ PIECES::W_PAWN, POS::E2, POS::E4 });
	CHESS.MAKE_MOVE({ PIECES::B_PAWN, POS::E7, POS::E5 });
	//CHESS.MAKE_MOVE({PIECES::W_KNIGHT, POS::G1, POS::F3});
	CHESS.MAKE_MOVE({ PIECES::W_KING, POS::E1, POS::E2 });

	CHESS.SHOW_BOARD();
	CHESS.SHOW_MOVE_LOG();
	return 0;
}