// pre-defined
#include <iostream>
#include <string>
#include <vector>

// chess
#include "../include/board.h"
#include "../include/movegen.h"
#include "../include/search.h"

using namespace std;

// ------- Instances ---------
CHESS_BOARD CHESS;
MOVE_GENERATOR GENERATOR(CHESS.GET_BOARD(), CHESS.GET_HISTORY());
SEARCH ENGINE(&CHESS, &GENERATOR);

// ------- Function Declerations --------
void DISPLAY_USER_INTERFACE();

void START_NEW_GAME(char play);

void ENGINE_MOVE();
bool PLAYER_MOVE();

bool CHECK_PLAYER_MOVE(int from, int to);
bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR);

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

// --------- main ---------
int main()
{	//MOVE_GENERATOR GEN(CHESS.GET_BOARD(), CHESS.GET_CASTLE_BOOLS(), CHESS.GET_HISTORY());
	//SEARCH ENGINE(&CHESS, &GEN);
	cout << "-------- // ZEUS CHESS ENGINE \\\\--------- " << endl;
	cout << "Press any key to start...";
	char x;
	cin >> x;

	while (true) {

		CHESS.SHOW_BOARD();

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

		//case 2: {
		//	CONTINUE();
		//}
		}
	}
	
	CHESS.SHOW_HISTORY();

	CHESS.SHOW_BOARD();

	CHESS.SHOW_CAPTURED_MOVE();
	return 0;
}

void START_NEW_GAME(char play)
{
	CHESS.RESET_BOARD();

	while (true) {
		if (play == 'b') {
			ENGINE_MOVE();
			DISPLAY_USER_INTERFACE();
			while (!PLAYER_MOVE()) {};
		}
		else {
			DISPLAY_USER_INTERFACE();
			if (!PLAYER_MOVE()) continue;
			ENGINE_MOVE();
		}
	}
}

void DISPLAY_USER_INTERFACE()
{
	CHESS.clearScreen();
	cout << "    --------------------- // ZEUS CHESS ENGINE \\\\------------------ " << endl << endl;
	CHESS.SHOW_BOARD();

	ENGINE.DISPLAY_SCORE();
	CHESS.SHOW_HISTORY();
}

void ENGINE_MOVE()
{
	Move move = ENGINE.FIND_BEST_MOVE(4);

	if (move.piece != INT_MIN)
		CHESS.MAKE_MOVE(move);
	else {
		
	}
}

bool PLAYER_MOVE()
{
	Move move;
	string sto, sfrom;
	
	cout << "\nEnter your move (FORMAT: POS= 'TO FROM'): ";
	cout << "\n---------------------------------------------\n";
	cout << "> ";
	cin >> sfrom >> sto;
	cout << "---------------------------------------------\n";
	cout << "\nCooking...";

	int from = CHESS.squareToMailbox(sfrom);
	int to = CHESS.squareToMailbox(sto);
	
	if (!CHECK_PLAYER_MOVE(from, to))
	{
		cout << "Invalid move played. Please try again..." << endl;
		return false;
	}

	move = { CHESS.GET_BOARD()[from], from, to };

	CHESS.MAKE_MOVE(move);
	return true;
}

bool CHECK_PLAYER_MOVE(int from, int to)
{
	GENERATOR.GENERATE_ALL(CHESS.GET_TURN());
	GENERATED_MOVES_BUNDLE GEN_BUNDLE = GENERATOR.GET_GENERATED_MOVES();
	Move* MOVES = GEN_BUNDLE.MOVES;
	bool isValid = false;

	for (int i = 0; i < GEN_BUNDLE.size; i++)
	{
		if (MOVES[i].pos == from && MOVES[i].target == to) {
			isValid = true;
			break;
		}
	}

	if (isValid)
	{
		Move move = { CHESS.GET_BOARD()[from], from, to };
		CHESS.MAKE_MOVE(move);
		if (!IS_VALID_MOVE(move, &GENERATOR))
			isValid = false;

		CHESS.UNMAKE_MOVE();
	}

	return isValid;
}

bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR)
{
	//// ------ Make Move -------
	//if (!CHESS->MAKE_MOVE(move)) return false;

	// ------ Check if the King is left under attack -------
	int KING = (!CHESS.GET_TURN()) ? PIECES::W_KING : PIECES::B_KING;
	int* BOARD = CHESS.GET_BOARD();

	for (int POS = 21; POS < 99; POS++)
	{
		if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;

		if (BOARD[POS] == KING)
		{
			// Illegal move (KING left under check)
			if (GENERATOR->CHECK_ATTACK(POS, !CHESS.GET_TURN()))
				return false;
			else
				return true;
		}
	}

	return false;
}