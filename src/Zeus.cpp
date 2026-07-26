// pre-defined
#include <iostream>
#include <string>
#include <vector>

// chess
#include "../include/types.h"
#include "../include/board.h"

using namespace std;

int main() 
{
	CHESS_BOARD CHESS;
	CHESS.SHOW_BOARD();

	CHESS.MAKE_MOVE(POS::E2, POS::E4);
	CHESS.MAKE_MOVE(POS::E7, POS::E5);
	CHESS.MAKE_MOVE(POS::G1, POS::F3);
	CHESS.MAKE_MOVE(POS::E1, POS::E2);

	CHESS.SHOW_BOARD();
	CHESS.SHOW_MOVE_LOG();
	return 0;
}