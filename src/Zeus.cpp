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

bool ENGINE_MOVE();
int PLAYER_MOVE();

int CHECK_PLAYER_MOVE(int from, int to, vector<Move> & moves);
bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR);
vector<Move> GET_VALID_MOVES();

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
{	
	cout << "    --------------------- // ZEUS CHESS ENGINE \\\\------------------ " << endl << endl;
	cout << "\Enter any key to start...";
	char x;
	cin >> x;

	while (true) {

		CHESS.clearScreen();
		cout << "    --------------------- // ZEUS CHESS ENGINE \\\\------------------ " << endl << endl;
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
			break;
		}

		//case 2: {
		//	CONTINUE();
		//}

		case 3: {
			cout << "Bye .. =]\n";
			exit(0);
			break;
		}
		}
	}
	

	return 0;
}

void START_NEW_GAME(char play)
{
	CHESS.RESET_BOARD();

	while (true) {
		if (play == 'b') {
			if (!ENGINE_MOVE())
				break;

			DISPLAY_USER_INTERFACE();

			int res;
			while ((res = PLAYER_MOVE()) == 0) {};
			if (res == -1) break;
			DISPLAY_USER_INTERFACE();
		}
		else {
			DISPLAY_USER_INTERFACE();

			int res;
			if (( res = PLAYER_MOVE()) == 0) continue;
			if (res == -1) break;

			DISPLAY_USER_INTERFACE();

			if (!ENGINE_MOVE())
				break;
		}
	}

	int choice = -1;

	cout << "Choose: " << endl;
	cout << "1. Back" << endl;
	cout << "2. exit" << endl;

	cout << "Your Choice: ";
	cin >> choice;

	switch (choice) {
	case 1: {
		return;
	}

	case 2: {
		cout << "\n> Bye .. =]";
		exit(0);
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

bool ENGINE_MOVE()
{
	cout << "\n > Cooking...";
	Move move = ENGINE.FIND_BEST_MOVE(4);

	if (move.piece != INT_MIN) {
		CHESS.MAKE_MOVE(move);
		return true;
	}
	else {
		int KING_POS = ((CHESS.GET_TURN()) ? CHESS.getWhiteKingPOS() : CHESS.getBlackKingPOS());
		
		if (KING_POS != -1) {
			if (GENERATOR.CHECK_ATTACK(KING_POS, CHESS.GET_TURN())) // checkmate
			{
				CHESS.clearScreen();
				CHESS.SHOW_BOARD();
				cout << " \n---------------- // CHECKMATE! YOU WON. GOOD GAME =] \\\\ ----------------\n\n";
			}
			else  // stalemate
			{
				CHESS.clearScreen();
				CHESS.SHOW_BOARD();
				cout << " \n---------------- // STALEMATE! THAT WAS A DRAW. GOOD GAME =] \\\\ ----------------\n\n";
			}
		}

		return false;
	}
}

int PLAYER_MOVE()
{
	string sto, sfrom;
	
	vector<Move> moves = GET_VALID_MOVES();

	// Checkmate and Stalemate check
	if (moves.empty())
	{
		int KING_POS = ((CHESS.GET_TURN()) ? CHESS.getWhiteKingPOS() : CHESS.getBlackKingPOS());

		if (KING_POS != -1) {
			if (GENERATOR.CHECK_ATTACK(KING_POS, CHESS.GET_TURN())) // checkmate
			{
				CHESS.clearScreen();
				CHESS.SHOW_BOARD();
				cout << " \n---------------- // CHECKMATE! YOU LOST. GOOD GAME =] \\\\ ----------------";
			}
			else  // stalemate
			{
				CHESS.clearScreen();
				CHESS.SHOW_BOARD();
				cout << " \n---------------- // STALEMATE! THAT WAS A DRAW. GOOD GAME =] \\\\ ----------------";
			}

			return -1;
		}
	}
	
	cout << "\nEnter your move (FORMAT: POS= 'TO FROM'): ";
	cout << "\n---------------------------------------------\n";
	cout << "> ";
	cin >> sfrom >> sto;
	cout << "---------------------------------------------\n";

	if (sfrom == "/exit")
	{
		cout << "\nExiting..." << endl;
		return -1;
	}

	int from = CHESS.squareToMailbox(sfrom);
	int to = CHESS.squareToMailbox(sto);
	
	int isValid = CHECK_PLAYER_MOVE(from, to, moves);
	
	if (isValid == 0)
	{
		cout << "Invalid move played. Please try again..." << endl;
		return 0;
	}

	// ASKING IF PROMOTION
	char PROM = '\0';

	if (CHESS.GET_BOARD()[from] == ((CHESS.GET_TURN()) ? PIECES::W_PAWN : PIECES::B_PAWN))
	{
		if ((CHESS.GET_TURN()) ?
			(from >= 31 && from <= 38 && to >= 21 && to <= 28) :
			(from >= 81 && from <= 88 && to >= 91 && to <= 98))
		{
			cout << "\nEnter which piece would you like to promote \n(Queen: 'q', Rook: 'r', Bishop: 'b', Knight: 'k'):";
			cout << "\n---------------------------------------------\n";
			cout << "> ";
			cin >> PROM;
			cout << "---------------------------------------------\n";
		}
	}

	Move mv = { CHESS.GET_BOARD()[from], from, to, PROM };

	CHESS.MAKE_MOVE(mv);
	return 1;
}

vector<Move> GET_VALID_MOVES()
{
	vector<Move> moves;
	GENERATOR.GENERATE_ALL(CHESS.GET_TURN(), CHESS.GET_CASTLING_RIGHTS());
	GENERATED_MOVES_BUNDLE GEN_BUNDLE = GENERATOR.GET_GENERATED_MOVES();
	Move* MOVES = GEN_BUNDLE.MOVES;

	for (int i = 0; i < GEN_BUNDLE.size; ++i) {
		if (!CHESS.MAKE_MOVE(MOVES[i])) continue;
		if (IS_VALID_MOVE(MOVES[i], &GENERATOR))
			moves.emplace_back(MOVES[i]);

		CHESS.UNMAKE_MOVE();
	}

	return moves;
}

int CHECK_PLAYER_MOVE(int from, int to, vector<Move> & moves)
{
	//GENERATOR.GENERATE_ALL(CHESS.GET_TURN());
	//GENERATED_MOVES_BUNDLE GEN_BUNDLE = GENERATOR.GET_GENERATED_MOVES();
	//Move* MOVES = GEN_BUNDLE.MOVES;
	int isValid = 0;

	for (int i = 0; i < moves.size(); i++)
	{
		if (moves[i].pos == from && moves[i].target == to) {
			isValid = 1;
			break;
		}
	}

	//for (int i = 0; i < GEN_BUNDLE.size; i++)
	//{
	//	if (MOVES[i].pos == from && MOVES[i].target == to) {
	//		isValid = 1;
	//		break;
	//	}
	//}

	//if (isValid == 1)
	//{
	//	Move move = { CHESS.GET_BOARD()[from], from, to };
	//	CHESS.MAKE_MOVE(move);
	//	if (!IS_VALID_MOVE(move, &GENERATOR))
	//		isValid = 0;

	//	CHESS.UNMAKE_MOVE();
	//}

	return isValid;
}

bool IS_VALID_MOVE(Move move, MOVE_GENERATOR* GENERATOR)
{
	//// ------ Make Move -------
	//if (!CHESS->MAKE_MOVE(move)) return false;

	// ------ Check if the King is left under attack -------
	int KING_POS = ((!CHESS.GET_TURN()) ? CHESS.getWhiteKingPOS() : CHESS.getBlackKingPOS());


	if (KING_POS != -1)
	{
		// Illegal move (KING left under check)
		if (GENERATOR->CHECK_ATTACK(KING_POS, !CHESS.GET_TURN()))
			return false;
		else
			return true;
	}

	return false;
}