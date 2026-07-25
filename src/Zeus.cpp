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

	if (CHESS.MAKE_MOVE(POS::E1, POS::E8))
		cout << "\nMove successfull.\n\n";
	else cout << "Enter valid position.";

	CHESS.SHOW_BOARD();
	CHESS.SHOW_MOVE_LOG();
	return 0;
}