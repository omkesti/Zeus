#include <iostream>

#include "../include/board.h"

bool CHESS_BOARD::isWhite(const int POS)
{
    if (BOARD[POS] >= 1 && BOARD[POS] <= 6)
        return true;
    else return false;
}

char CHESS_BOARD::PIECE_MAP(int piece) {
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

std::string CHESS_BOARD::PIECE_ART(int piece, int line) {
    const char** art = nullptr;

    switch (piece)
    {
    case PIECES::W_PAWN:   case PIECES::B_PAWN:   art = (const char**)ART_PAWN;   break;
    case PIECES::W_KNIGHT: case PIECES::B_KNIGHT: art = (const char**)ART_KNIGHT; break;
    case PIECES::W_BISHOP: case PIECES::B_BISHOP: art = (const char**)ART_BISHOP; break;
    case PIECES::W_ROOK:   case PIECES::B_ROOK:   art = (const char**)ART_ROOK;   break;
    case PIECES::W_QUEEN:  case PIECES::B_QUEEN:  art = (const char**)ART_QUEEN;  break;
    case PIECES::W_KING:   case PIECES::B_KING:   art = (const char**)ART_KING;   break;
    default:                                      art = (const char**)ART_EMPTY;  break;
    }

    std::string s = art[line];

    // Replace '#' with the colour-specific letter (reuses your PIECE_MAP)
    for (char& c : s)
        if (c == '#') c = PIECE_MAP(piece);

    return s;
}

void CHESS_BOARD::UPDATE_MOVE(int pos, int target, char PROM)
{
    // NEW LOGIC
    HISTORY_TRACKER++;

    // ------- Reset en-pessant tracker ------
    HISTORY[HISTORY_TRACKER].en_Pessant_SQUARE = -1;

    // ------- Adding move to History --------
    HISTORY[HISTORY_TRACKER].move = { BOARD[pos], pos, target, PROM };

    // ------- Adding captured entity --------
    HISTORY[HISTORY_TRACKER].PIECE_CAPTURED = BOARD[target];

    // ------- Adding Castling Rights --------
    HISTORY[HISTORY_TRACKER].CASTLING_RIGHTS = CASTLING_RIGHTS;
    CASTLING_RIGHT_CHECK(pos, target);

    // ------- Adding/Playing EnPessant if done ------
    if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_PAWN : PIECES::B_PAWN))
    {
        if ((BOARD[target] == PIECES::EMPTY) &&
            (((WHITE_TURN) ? (pos - target) : (target - pos)) == 11 ||
                ((WHITE_TURN) ? (pos - target) : (target - pos)) == 9))
        {
            HISTORY[HISTORY_TRACKER].en_Pessant_SQUARE = ((WHITE_TURN) ? (target + 10) : (target - 10));
            BOARD[(WHITE_TURN) ? (target + 10) : (target - 10)] = PIECES::EMPTY;
        }
    }

    // If there is a castling move
    if (BOARD[pos] == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
        if (target - pos == 2) {
            BOARD[target - 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
            BOARD[target + 1] = PIECES::EMPTY;
        }
        else if (pos - target == 2) {
            BOARD[target + 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
            BOARD[target - 2] = PIECES::EMPTY;
        }
    }

    // Moving Regular Pieces
    BOARD[target] = BOARD[pos];
    BOARD[pos] = PIECES::EMPTY;

    // PROMOTION
    switch (PROM) {
    case 'q': BOARD[target] = (WHITE_TURN) ? PIECES::W_QUEEN : PIECES::B_QUEEN; break;
    case 'r': BOARD[target] = (WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK; break;
    case 'b': BOARD[target] = (WHITE_TURN) ? PIECES::W_BISHOP : PIECES::B_BISHOP; break;
    case 'k': BOARD[target] = (WHITE_TURN) ? PIECES::W_KNIGHT : PIECES::B_KNIGHT; break;
    }

    //if (BOARD[target] == ((WHITE_TURN) ? PIECES::W_PAWN : PIECES::B_PAWN))
    //{
    //    if ((WHITE_TURN) ?
    //        (pos >= 31 && pos <= 38 && target >= 21 && target <= 28) :
    //        (pos >= 81 && pos <= 88 && target >= 91 && target <= 98))
    //    {
    //        switch (PROM) {
    //        case 'q': BOARD[target] = (WHITE_TURN) ? PIECES::W_QUEEN : PIECES::B_QUEEN; break;
    //        case 'r': BOARD[target] = (WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK; break;
    //        case 'b': BOARD[target] = (WHITE_TURN) ? PIECES::W_BISHOP : PIECES::B_BISHOP; break;
    //        case 'k': BOARD[target] = (WHITE_TURN) ? PIECES::W_KNIGHT : PIECES::B_KNIGHT; break;
    //        }
    //    }
    //}

    // Updating the king position
    if (BOARD[target] == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
        (WHITE_TURN) ? WKING_POS = target : BKING_POS = target;
    }

    // ------ TURN switching -------
    WHITE_TURN = !WHITE_TURN;
}

void CHESS_BOARD::CASTLING_RIGHT_CHECK(const int pos, const int target)
{
    CASTLING_RIGHTS &= CASTLING_MASKS[pos];
    CASTLING_RIGHTS &= CASTLING_MASKS[target];
}

void CHESS_BOARD::INVALID()
{
    std::cout << "\nInvalid Move Played.\n";
}

void CHESS_BOARD::clearScreen() {
    // \033[H moves the cursor to the top-left corner
    // \033[2J clears the entire screen
    // \033[3J clears the scrollback buffer (optional)
    std::cout << "\033[H\033[2J\033[3J" << std::flush;
}

int* CHESS_BOARD::GET_BOARD()
    {
        return BOARD;
    }

void CHESS_BOARD::SHOW_BOARD() {
        //clearScreen();

        const std::string border = "    +-------+-------+-------+-------+-------+-------+-------+-------+\n";

        std::cout << border;

        for (int rank = 2; rank <= 9; rank++)
        {
            for (int line = 0; line < 3; line++)
            {
                // Rank label on the middle line only
                if (line == 1) std::cout << "  " << (10 - rank) << " ";
                else           std::cout << "    ";

                for (int file = 1; file <= 8; file++)
                {
                    int sq = rank * 10 + file;
                    std::cout << '|' << PIECE_ART(BOARD[sq], line);
                }
                std::cout << "|\n";
            }
            std::cout << border;
        }

        //std::cout << "\n";
        std::cout << "       a       b       c       d       e       f       g       h\n\n";
    }

void CHESS_BOARD::SHOW_HISTORY()
    {
        std::cout << "\n---- Move Log ----";
        std::cout << "\nPiece - From - To\n";

        for (int i = 0; i <= HISTORY_TRACKER; i++)
        {
            std::cout << pieceToString(HISTORY[i].move.piece) << "  |  " <<
                mailboxToSquare(HISTORY[i].move.pos) << "  |  " <<
                mailboxToSquare(HISTORY[i].move.target) << std::endl;
        }
    }

bool CHESS_BOARD::MAKE_MOVE(Move move)
    {
        if ((BOARD[move.pos] != PIECES::EMPTY && BOARD[move.pos] != PIECES::OFF) &&
            (BOARD[move.target] != PIECES::OFF) && ((WHITE_TURN) ? isWhite(move.pos) : !isWhite(move.pos)))
        {
            UPDATE_MOVE(move.pos, move.target, move.promo);
            return true;
        }
        else
        {
            INVALID();
            return false;
        }
    }

bool CHESS_BOARD::UNMAKE_MOVE()
    {
        // NEW LOGIC

        // -------- 
        WHITE_TURN = !WHITE_TURN;
        if (HISTORY_TRACKER == -1) return false;

        BoardState STATE = HISTORY[HISTORY_TRACKER--];
        Move move = STATE.move;

        // ---------- Updating physically on BOARD ---------

        // Updating MAIN Pieces
        BOARD[move.target] = STATE.PIECE_CAPTURED;
        BOARD[move.pos] = move.piece;

        // PROMOTION HANDLING
        //if (BOARD[move.piece] == ((WHITE_TURN) ? PIECES::W_PAWN : PIECES::B_PAWN))
        //{
        //    if ((WHITE_TURN) ?
        //        (move.pos >= 31 && move.pos <= 38 && move.target >= 21 && move.target <= 28) :
        //        (move.pos >= 81 && move.pos <= 88 && move.target >= 91 && move.target <= 98))
        //    {
        //       
        //    }
        //}

        // Updating the King Positions
        if (BOARD[move.pos] == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            (WHITE_TURN) ? WKING_POS = move.pos : BKING_POS = move.pos;
        }

        // Updating Rook if there was a castling move
        if (move.piece == ((WHITE_TURN) ? PIECES::W_KING : PIECES::B_KING)) {
            if (move.target - move.pos == 2) {
                BOARD[move.target + 1] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target - 1] = PIECES::EMPTY;
            }
            else if (move.pos - move.target == 2) {
                BOARD[move.target - 2] = ((WHITE_TURN) ? PIECES::W_ROOK : PIECES::B_ROOK);
                BOARD[move.target + 1] = PIECES::EMPTY;
            }
        }

        // En-Pessant Updating
        if (STATE.en_Pessant_SQUARE != -1)
        {
            BOARD[(WHITE_TURN) ? (move.target + 10) : (move.target - 10)] = ((WHITE_TURN) ? PIECES::B_PAWN : PIECES::W_PAWN);
        }

        // Restoring Castling Rights
        CASTLING_RIGHTS = STATE.CASTLING_RIGHTS;

        return true;
    }

void CHESS_BOARD::SHOW_CAPTURED_MOVE()
    {
        std::cout << "\n ----------- Captured Piece Log -----------\n";

        for (int i = 0; i <= HISTORY_TRACKER; i++) {
            if (HISTORY[i].PIECE_CAPTURED != 0 && HISTORY[i].PIECE_CAPTURED != -1) {
                std::cout << HISTORY[i].PIECE_CAPTURED << "    |    " << HISTORY_TRACKER << std::endl;
            }
        }
    }

bool CHESS_BOARD::GET_TURN()
    {
        return WHITE_TURN;
    }

const bool* CHESS_BOARD::GET_CASTLE_BOOLS()
    {
        return VALID_CASTLE_BOOLS;
    }

HISTORY_BUNDLE* CHESS_BOARD::GET_HISTORY()
    {
        return &HISTORY_getter;
    }

void CHESS_BOARD::RESET_BOARD()
    {
        while (HISTORY_TRACKER > -1) { UNMAKE_MOVE(); }
    }

std::string CHESS_BOARD::mailboxToSquare(int mailboxIndex) {
    int fileNumber = mailboxIndex % 10;
    int rankNumber = 10 - (mailboxIndex / 10);

    if (fileNumber < 1 || fileNumber > 8 ||
        rankNumber < 1 || rankNumber > 8) {
        throw std::invalid_argument("Invalid mailbox index");
    }

    char file = 'a' + fileNumber - 1;
    char rank = '0' + rankNumber;

    return std::string(1, file) + rank;
}

int CHESS_BOARD::squareToMailbox(const std::string& square) {
    if (square.size() != 2)
        throw std::invalid_argument("Invalid square format");

    char file = square[0];
    char rank = square[1];

    if (file < 'a' || file > 'h' || rank < '1' || rank > '8')
        throw std::invalid_argument("Invalid chess square");

    int fileNumber = file - 'a' + 1;
    int rankNumber = rank - '0';

    return (10 - rankNumber) * 10 + fileNumber;
}

std::string CHESS_BOARD::pieceToString(int piece) {
    switch (piece) {
    case PIECES::EMPTY:    return "EMPTY";
    case PIECES::OFF:      return "OFF";

    case PIECES::W_PAWN:   return "W_PAWN";
    case PIECES::W_KNIGHT: return "W_KNIGHT";
    case PIECES::W_BISHOP: return "W_BISHOP";
    case PIECES::W_ROOK:   return "W_ROOK";
    case PIECES::W_QUEEN:  return "W_QUEEN";
    case PIECES::W_KING:   return "W_KING";

    case PIECES::B_PAWN:   return "B_PAWN";
    case PIECES::B_KNIGHT: return "B_KNIGHT";
    case PIECES::B_BISHOP: return "B_BISHOP";
    case PIECES::B_ROOK:   return "B_ROOK";
    case PIECES::B_QUEEN:  return "B_QUEEN";
    case PIECES::B_KING:   return "B_KING";

    default:
        return "UNKNOWN";
    }
}

int CHESS_BOARD::findKing(bool isTurnWhite)
{
    int KING = (isTurnWhite) ? PIECES::W_KING : PIECES::B_KING;
    for (int POS = 21; POS < 99; POS++)
    {
        if (BOARD[POS] == PIECES::EMPTY || BOARD[POS] == PIECES::OFF) continue;

        if (BOARD[POS] == KING)
        {
            return POS;
        }
    }

    return -1;
}

int CHESS_BOARD::getWhiteKingPOS()
{
    return WKING_POS;
}

int CHESS_BOARD::getBlackKingPOS()
{
    return BKING_POS;
}