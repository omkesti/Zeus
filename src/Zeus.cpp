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
	MOVE_GENERATOR GEN(CHESS.GET_BOARD());
	CHESS.SHOW_BOARD();
	//GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());

	CHESS.MAKE_MOVE({ PIECES::W_PAWN, POS::H2, POS::H4 });
	CHESS.MAKE_MOVE({ PIECES::B_PAWN, POS::H7, POS::H5 });

	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());

	CHESS.SHOW_BOARD();

	//cout << GEN.isWhite(91);

	//cout << CHESS.GET_BOARD()[21];

	//CHESS.SHOW_MOVE_LOG();
	GEN.SHOW_ALLMOVES();
	return 0;
}