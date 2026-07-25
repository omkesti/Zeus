#pragma once

// built-in
#include <iostream>
#include <vector>
#include <regex>

// defined
#include "types.h"

std::regex VALID_POS("^[A-H][1-8]$");

class CHESS_BOARD 
{
private:
    std::vector<std::vector<int>> MOVE_LOG;
    int BOARD[120] =
    {
        // 0 - 19
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,

        // Rank 8
        PIECES::OFF,
        PIECES::B_ROOK,PIECES::B_KNIGHT,PIECES::B_BISHOP,PIECES::B_QUEEN,
        PIECES::B_KING,PIECES::B_BISHOP,PIECES::B_KNIGHT,PIECES::B_ROOK,
        PIECES::OFF,

        // Rank 7
        PIECES::OFF,
        PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,
        PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,PIECES::B_PAWN,
        PIECES::OFF,

        // Rank 6
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 5
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 4
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 3
        PIECES::OFF,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,PIECES::EMPTY,
        PIECES::OFF,

        // Rank 2
        PIECES::OFF,
        PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,
        PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,PIECES::W_PAWN,
        PIECES::OFF,

        // Rank 1
        PIECES::OFF,
        PIECES::W_ROOK,PIECES::W_KNIGHT,PIECES::W_BISHOP,PIECES::W_QUEEN,
        PIECES::W_KING,PIECES::W_BISHOP,PIECES::W_KNIGHT,PIECES::W_ROOK,
        PIECES::OFF,

        // 100 - 119
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,
        PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF,PIECES::OFF
    };

public:
    char PIECE_MAP(int piece) {
        switch (piece)
        {
            case PIECES::EMPTY:    return '.';

            case PIECES::W_PAWN:   return 'P';
            case PIECES::W_KNIGHT: return 'N';
            case PIECES::W_BISHOP: return 'B';
            case PIECES::W_ROOK:   return 'R';
            case PIECES::W_QUEEN:  return 'Q';
            case PIECES::W_KING:   return 'K';

            case PIECES::B_PAWN:   return 'p';
            case PIECES::B_KNIGHT: return 'n';
            case PIECES::B_BISHOP: return 'b';
            case PIECES::B_ROOK:   return 'r';
            case PIECES::B_QUEEN:  return 'q';
            case PIECES::B_KING:   return 'k';

            default: return 'X';
        }
    }

    void SHOW_BOARD() {
        std::cout << "  +-----------------+\n";

        for (int rank = 2; rank <= 9; rank++)
        {
            std::cout << 10 - rank << " | ";

            for (int file = 1; file <= 8; file++)
            {
                int sq = rank * 10 + file;
                std::cout << PIECE_MAP(BOARD[sq]) << ' ';
            }

            std::cout << "| " << '\n';
        }

        std::cout << "  +-----------------+\n";
        std::cout << "    a b c d e f g h\n";
    }

    void ADD_MOVE(int pic, int pos, int target) {
        MOVE_LOG.push_back({pic, pos, target});
    }

    void SHOW_MOVE_LOG() 
    {
        for (int i = 0; i < MOVE_LOG.size(); i++) 
        {
            for (int j = 0; j < MOVE_LOG[i].size(); j++)
            {
                std::cout << MOVE_LOG[i][j] << "    ";
            }
            std::cout << "\n";
        }
    }

    bool MAKE_MOVE(int pos, int target) 
    {
        if (BOARD[pos] != PIECES::EMPTY) 
        {
            ADD_MOVE(BOARD[pos], pos, target);
            BOARD[target] = BOARD[pos];
            BOARD[pos] = PIECES::EMPTY;
            return 1;
        }
        else return 0;
    }
};