#pragma once

// built-in
#include <iostream>
#include <vector>

// defined
#include "types.h"

class CHESS_BOARD {
private:
	int BOARD[64] = {
		PIECES::B_ROOK,PIECES::B_KNIGHT,PIECES::B_BISHOP,PIECES::B_QUEEN,PIECES::B_KING,PIECES::B_BISHOP,PIECES::B_KNIGHT,PIECES::B_ROOK,
		PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,
		PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
		PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
		PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
		PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
		PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,
		PIECES::W_ROOK,PIECES::W_KNIGHT,PIECES::W_BISHOP,PIECES::W_QUEEN,PIECES::W_KING,PIECES::W_BISHOP,PIECES::W_KNIGHT,PIECES::W_ROOK,
	};

public:
	void SHOW_BOARD() {
        std::string lightSquare = "\033[47m";
        std::string darkSquare = "\033[40m";
        std::string textStyle = "\033[1;31m"; 
        std::string reset = "\033[0m";

        std::cout << "\n";

        for (int i = 0; i < 64; ++i) {
            int row = i / 8;
            int col = i % 8;

            if (col == 0) {
                std::cout << 8 - row << "  ";
            }

            std::string bg = ((row + col) % 2 == 0) ? lightSquare : darkSquare;

            std::string pieceStr;
            if (BOARD[i] == 0) {
                pieceStr = "  ";  // Two spaces for empty squares
            }
            else if (BOARD[i] > 0) {
                pieceStr = "+" + std::to_string(BOARD[i]); // e.g., "+1" (Two characters)
            }
            else {
                pieceStr = std::to_string(BOARD[i]); // e.g., "-1" (Two characters)
            }

            std::cout << bg << " " << textStyle << pieceStr << bg << " " << reset;

            if (col == 7) {
                std::cout << "\n";
            }
        }
        std::cout << "    a   b   c   d   e   f   g   h\n";
	}
};