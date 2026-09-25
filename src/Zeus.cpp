// pre-defined
#include <iostream>
#include <string>
#include <vector>

// chess
#include "../include/types.h"
#include "../include/board.h"
#include "../include/movegen.h"
#include "../include/search.h"

using namespace std;

int main() 
{
	CHESS_BOARD CHESS;
	MOVE_GENERATOR GEN(CHESS.GET_BOARD(), CHESS.GET_CASTLE_BOOLS(), CHESS.GET_MOVE_LOG());
	SEARCH ENGINE(CHESS, GEN);
	CHESS.SHOW_BOARD();

	CHESS.MAKE_MOVE({ PIECES::W_KNIGHT, POS::G1, POS::F3 });
	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	cout << "\n\n";
	CHESS.SHOW_BOARD();
	CHESS.MAKE_MOVE({ PIECES::B_PAWN, POS::D7, POS::D5 });
	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	cout << "\n\n";
	CHESS.SHOW_BOARD();

	// Searching tests

	CHESS.MAKE_MOVE({ PIECES::W_KNIGHT, POS::F1, POS::F5 });
	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	cout << "\n\n";
	CHESS.SHOW_BOARD();
	CHESS.MAKE_MOVE({ PIECES::B_KNIGHT, POS::B8, POS::C6 });
	GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	cout << "\n\n";
	CHESS.SHOW_BOARD();

	//CHESS.MAKE_MOVE({ PIECES::W_BISHOP, POS::F1, POS::C4 });
	//GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	//cout << "\n\n";
	//CHESS.SHOW_BOARD();
	//CHESS.MAKE_MOVE({ PIECES::B_BISHOP, POS::F8, POS::C5 });
	//GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	//cout << "\n\n";
	//CHESS.SHOW_BOARD();

	CHESS.SHOW_MOVE_LOG();
	ENGINE.DISPLAY_SCORE();
	GEN.SHOW_ALLMOVES();
	return 0;
}