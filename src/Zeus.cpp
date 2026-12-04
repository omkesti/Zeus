// pre-defined
#include <iostream>
#include <string>
#include <vector>

// chess
#include "../src/board.cpp"
#include "../include/movegen.h"
#include "../include/search.h"

using namespace std;

CHESS_BOARD CHESS;
MOVE_GENERATOR GENERATOR(CHESS.GET_BOARD(), CHESS.GET_HISTORY());
SEARCH ENGINE(&CHESS, &GENERATOR);

void START_NEW_GAME(char play);
void test(CHESS_BOARD & CHESS)
{
	CHESS.MAKE_MOVE({ PIECES::W_PAWN, POS::E2, POS::E4 });
	CHESS.SHOW_BOARD();
	CHESS.MAKE_MOVE({ PIECES::B_PAWN, POS::D7, POS::D5 });
	CHESS.SHOW_BOARD();

	CHESS.MAKE_MOVE({ PIECES::W_PAWN, POS::E4, POS::E5 });
	CHESS.SHOW_BOARD();
	CHESS.MAKE_MOVE({ PIECES::B_KNIGHT, POS::B8, POS::C6 });
	CHESS.SHOW_BOARD();

	CHESS.MAKE_MOVE({ PIECES::W_PAWN, POS::E5, POS::D6 });
	CHESS.SHOW_BOARD();
	//CHESS.MAKE_MOVE({ PIECES::B_BISHOP, POS::F8, POS::C5 });
	//CHESS.SHOW_BOARD();

	//CHESS.MAKE_MOVE({ PIECES::W_KING, POS::E1, POS::C1 });
	//CHESS.SHOW_BOARD();

	//CHESS.UNMAKE_MOVE();
	//CHESS.UNMAKE_MOVE();
	//CHESS.UNMAKE_MOVE();
	//CHESS.UNMAKE_MOVE();
	//CHESS.UNMAKE_MOVE();
	CHESS.SHOW_BOARD();

	//CHESS.MAKE_MOVE({ PIECES::W_BISHOP, POS::F1, POS::C4 });
	//GEN.GENERATE_ALL(CHESS.GET_BOARD(), CHESS.GET_TURN());
	//cout << "\n\n";
	//CHESS.SHOW_BOARD();
	//CHESS.MAKE_MOVE({ PIECES::B_BISHOP, POS::F8, POS::C5 });
	//GEN.GENERATE_ALL(CHESS.GET_TURN());
	//cout << "\n\n";
	//CHESS.SHOW_BOARD();

	//ENGINE.EVALUATE();
}

int main() 
{	//MOVE_GENERATOR GEN(CHESS.GET_BOARD(), CHESS.GET_CASTLE_BOOLS(), CHESS.GET_HISTORY());
	//SEARCH ENGINE(&CHESS, &GEN);
	cout << "-------- // ZEUS CHESS ENGINE \\\\--------- " << endl;
	cout << "Press any key to start...";
	char x;
	cin >> x;

	while (true) {

		SHOW_BOARD();

		int choice = -1;

		cout << "Choose: " << endl;
		cout << "1. Start new game: " << endl;
		cout << "2. Continue." << endl;
		cout << "3. exit" << endl;

		cout << "Your Choice: ";
		cin >> choice;

		switch (choice) {
		case 1: {
			char isW = '\n';
			cout << endl << "White or Black (w/b): ";
			cin >> isW;

			START_NEW_GAME(isW);
		}

		case 2: {
			CONTINUE();
		}
		}
	}
	
	CHESS.SHOW_HISTORY();

	CHESS.SHOW_BOARD();

	CHESS.SHOW_CAPTURED_MOVE();
	return 0;
}

void START_NEW_GAME(char play)
{
	RESET_BOARD();

	while (true) {
		SHOW_BOARD();

		if (play == 'b') {
			ENGINE_MOVE();
		}
	}
}