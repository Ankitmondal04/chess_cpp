#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <algorithm>
#include <iomanip>

// ======================== ENUMS ========================
enum PieceType {
    PAWN, BISHOP, KNIGHT, ROOK, QUEEN, KING, NONE
};

// ======================== PIECE STRUCTURE ========================
struct Piece {
    bool isWhite;
    PieceType type;
    bool hasMoved;

    Piece() : isWhite(true), type(NONE), hasMoved(false) {}

    Piece(bool color, PieceType pType)
        : isWhite(color), type(pType), hasMoved(false) {}

    std::string getLabel() const {
        if (type == NONE) return "    ";
        std::string label = isWhite ? " w" : " b";
        switch (type) {
            case PAWN:   label += "P "; break;
            case BISHOP: label += "B "; break;
            case KNIGHT: label += "N "; break;
            case ROOK:   label += "R "; break;
            case QUEEN:  label += "Q "; break;
            case KING:   label += "K "; break;
            default:     label += "  "; break;
        }
        return label;
    }

    bool isEmpty() const { return type == NONE; }
};

// ======================== MOVE RECORD ========================
struct MoveRecord {
    std::string pieceName;
    int fromRow, fromCol;
    int toRow, toCol;
    std::string special; // "castling", "en passant", "promotion", etc.
};

// ======================== CHESS CLASS ========================
class Chess {
private:
    std::vector<std::vector<Piece>> board;
    bool whiteTurn;
    bool gameOver;
    std::string winner;

    // En passant tracking
    int enPassantTargetRow;
    int enPassantTargetCol;

    // King positions
    int whiteKingRow, whiteKingCol;
    int blackKingRow, blackKingCol;

    // Move history
    std::vector<MoveRecord> whiteMoves;
    std::vector<MoveRecord> blackMoves;

    // -------------------- INITIALIZATION --------------------
    void initBoard() {
        board.assign(8, std::vector<Piece>(8, Piece()));

        board[0][0] = Piece(true, ROOK);
        board[0][1] = Piece(true, KNIGHT);
        board[0][2] = Piece(true, BISHOP);
        board[0][3] = Piece(true, QUEEN);
        board[0][4] = Piece(true, KING);
        board[0][5] = Piece(true, BISHOP);
        board[0][6] = Piece(true, KNIGHT);
        board[0][7] = Piece(true, ROOK);

        for (int c = 0; c < 8; c++)
            board[1][c] = Piece(true, PAWN);

        for (int c = 0; c < 8; c++)
            board[6][c] = Piece(false, PAWN);

        board[7][0] = Piece(false, ROOK);
        board[7][1] = Piece(false, KNIGHT);
        board[7][2] = Piece(false, BISHOP);
        board[7][3] = Piece(false, QUEEN);
        board[7][4] = Piece(false, KING);
        board[7][5] = Piece(false, BISHOP);
        board[7][6] = Piece(false, KNIGHT);
        board[7][7] = Piece(false, ROOK);

        whiteKingRow = 0; whiteKingCol = 4;
        blackKingRow = 7; blackKingCol = 4;
    }

    // -------------------- DISPLAY --------------------
    void printBoard() const {
        std::cout << "\n     1.     2.     3.     4.     5.     6.     7.     8.\n";
        for (int r = 0; r < 8; r++) {
            std::cout << "   ______ ______ ______ ______ ______ ______ ______ ______\n";
            std::cout << "  |      |      |      |      |      |      |      |      |\n";
            std::cout << (r + 1) << ".|";
            for (int c = 0; c < 8; c++) {
                std::cout << " " << board[r][c].getLabel() << " |";
            }
            std::cout << "\n";
            std::cout << "  |______|______|______|______|______|______|______|______|\n";
        }
        std::cout << "\n";
    }

    // -------------------- PIECE STATUS --------------------
    void printPieceStatus() const {
    // Collect white pieces
    std::vector<std::string> whiteList;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            const Piece& p = board[r][c];
            if (!p.isEmpty() && p.isWhite) {
                std::string entry = "  " + getPieceTypeName(p.type)
                                  + " at (" + std::to_string(r + 1) + ", " + std::to_string(c + 1) + ")"
                                  + (p.hasMoved ? " [moved]" : "");
                whiteList.push_back(entry);
            }
        }
    }

    // Collect black pieces
    std::vector<std::string> blackList;
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            const Piece& p = board[r][c];
            if (!p.isEmpty() && !p.isWhite) {
                std::string entry = "  " + getPieceTypeName(p.type)
                                  + " at (" + std::to_string(r + 1) + ", " + std::to_string(c + 1) + ")"
                                  + (p.hasMoved ? " [moved]" : "");
                blackList.push_back(entry);
            }
        }
    }

    const int colWidth = 38;
    size_t maxRows = std::max(whiteList.size(), blackList.size());

    std::cout << std::left << std::setw(colWidth) << "--- White Pieces ---"
              << "| " << "--- Black Pieces ---" << "\n";
    std::cout << std::string(colWidth, '-') << "+" << std::string(colWidth, '-') << "\n";

    for (size_t i = 0; i < maxRows; i++) {
        if (i < whiteList.size())
            std::cout << std::left << std::setw(colWidth) << whiteList[i];
        else
            std::cout << std::left << std::setw(colWidth) << " ";

        std::cout << "| ";

        if (i < blackList.size())
            std::cout << blackList[i];

        std::cout << "\n";
    }
    std::cout << std::string(colWidth, '-') << "+" << std::string(colWidth, '-') << "\n\n";
}

    // -------------------- MOVE HISTORY SIDE BY SIDE --------------------
    void printMoveHistory() const {
        if (whiteMoves.empty() && blackMoves.empty()) return;

        std::cout << "========================================================================\n";
        std::cout << "                           MOVE HISTORY\n";
        std::cout << "========================================================================\n";
        std::cout << " No. | White                              | Black\n";
        std::cout << "-----+------------------------------------+------------------------------------\n";

        size_t maxMoves = std::max(whiteMoves.size(), blackMoves.size());
        for (size_t i = 0; i < maxMoves; i++) {
            std::cout << " " << std::setw(3) << (i + 1) << " | ";

            if (i < whiteMoves.size()) {
                std::string wMove = formatMove(whiteMoves[i]);
                std::cout << std::left << std::setw(35) << wMove;
            } else {
                std::cout << std::left << std::setw(35) << " ";
            }

            std::cout << "| ";

            if (i < blackMoves.size()) {
                std::string bMove = formatMove(blackMoves[i]);
                std::cout << std::left << bMove;
            }

            std::cout << "\n";
        }
        std::cout << "========================================================================\n\n";
    }

    std::string formatMove(const MoveRecord& m) const {
        std::string result = m.pieceName + " (" 
                           + std::to_string(m.fromRow) + ", " + std::to_string(m.fromCol)
                           + ") -> (" 
                           + std::to_string(m.toRow) + ", " + std::to_string(m.toCol) + ")";
        if (!m.special.empty()) {
            result += " [" + m.special + "]";
        }
        return result;
    }

    std::string getPieceTypeName(PieceType t) const {
        switch (t) {
            case PAWN:   return "Pawn  ";
            case BISHOP: return "Bishop";
            case KNIGHT: return "Knight";
            case ROOK:   return "Rook  ";
            case QUEEN:  return "Queen ";
            case KING:   return "King  ";
            default:     return "      ";
        }
    }

    std::string getPieceTypeNameTrimmed(PieceType t) const {
        switch (t) {
            case PAWN:   return "Pawn";
            case BISHOP: return "Bishop";
            case KNIGHT: return "Knight";
            case ROOK:   return "Rook";
            case QUEEN:  return "Queen";
            case KING:   return "King";
            default:     return "?";
        }
    }

    // -------------------- PATH CLEAR CHECKS --------------------
    bool isPathClearStraight(int r1, int c1, int r2, int c2) const {
        int dr = 0, dc = 0;
        if (r2 > r1) dr = 1; else if (r2 < r1) dr = -1;
        if (c2 > c1) dc = 1; else if (c2 < c1) dc = -1;

        int cr = r1 + dr, cc = c1 + dc;
        while (cr != r2 || cc != c2) {
            if (!board[cr][cc].isEmpty()) return false;
            cr += dr;
            cc += dc;
        }
        return true;
    }

    bool isPathClearDiagonal(int r1, int c1, int r2, int c2) const {
        int dr = (r2 > r1) ? 1 : -1;
        int dc = (c2 > c1) ? 1 : -1;

        int cr = r1 + dr, cc = c1 + dc;
        while (cr != r2 || cc != c2) {
            if (!board[cr][cc].isEmpty()) return false;
            cr += dr;
            cc += dc;
        }
        return true;
    }

    // -------------------- PIECE MOVEMENT RULES --------------------
    bool isValidPieceMove(int r1, int c1, int r2, int c2, bool checkCastling = true) const {
        const Piece& src = board[r1][c1];
        const Piece& dst = board[r2][c2];

        if (!dst.isEmpty() && dst.isWhite == src.isWhite) return false;

        int dr = r2 - r1;
        int dc = c2 - c1;
        int absDr = std::abs(dr);
        int absDc = std::abs(dc);

        switch (src.type) {
            case PAWN: {
                int direction = src.isWhite ? 1 : -1;
                int startRow = src.isWhite ? 1 : 6;

                if (dc == 0 && dr == direction && dst.isEmpty())
                    return true;
                if (dc == 0 && dr == 2 * direction && r1 == startRow
                    && dst.isEmpty() && board[r1 + direction][c1].isEmpty())
                    return true;
                if (absDc == 1 && dr == direction && !dst.isEmpty() && dst.isWhite != src.isWhite)
                    return true;
                if (absDc == 1 && dr == direction && dst.isEmpty()
                    && r2 == enPassantTargetRow && c2 == enPassantTargetCol)
                    return true;
                return false;
            }

            case KNIGHT:
                return (absDr == 2 && absDc == 1) || (absDr == 1 && absDc == 2);

            case BISHOP:
                if (absDr != absDc || absDr == 0) return false;
                return isPathClearDiagonal(r1, c1, r2, c2);

            case ROOK:
                if (dr != 0 && dc != 0) return false;
                if (dr == 0 && dc == 0) return false;
                return isPathClearStraight(r1, c1, r2, c2);

            case QUEEN:
                if (absDr == absDc && absDr != 0)
                    return isPathClearDiagonal(r1, c1, r2, c2);
                if ((dr == 0 || dc == 0) && (dr != 0 || dc != 0))
                    return isPathClearStraight(r1, c1, r2, c2);
                return false;

            case KING: {
                if (absDr <= 1 && absDc <= 1 && (absDr + absDc > 0))
                    return true;
                if (checkCastling && !src.hasMoved && dr == 0 && absDc == 2)
                    return canCastle(r1, c1, dc > 0);
                return false;
            }

            default:
                return false;
        }
    }

    // -------------------- CASTLING --------------------
    bool canCastle(int kingRow, int kingCol, bool kingSide) const {
        const Piece& king = board[kingRow][kingCol];
        if (king.hasMoved) return false;

        int rookCol = kingSide ? 7 : 0;
        const Piece& rook = board[kingRow][rookCol];
        if (rook.isEmpty() || rook.type != ROOK || rook.hasMoved) return false;
        if (rook.isWhite != king.isWhite) return false;

        int startCol = std::min(kingCol, rookCol) + 1;
        int endCol = std::max(kingCol, rookCol);
        for (int c = startCol; c < endCol; c++) {
            if (!board[kingRow][c].isEmpty()) return false;
        }

        if (isSquareAttacked(kingRow, kingCol, !king.isWhite)) return false;

        int step = kingSide ? 1 : -1;
        for (int i = 1; i <= 2; i++) {
            int testCol = kingCol + step * i;
            if (isSquareAttacked(kingRow, testCol, !king.isWhite)) return false;
        }

        return true;
    }

    // -------------------- ATTACK DETECTION --------------------
    bool isSquareAttacked(int row, int col, bool byWhite) const {
        for (int r = 0; r < 8; r++) {
            for (int c = 0; c < 8; c++) {
                const Piece& p = board[r][c];
                if (p.isEmpty() || p.isWhite != byWhite) continue;
                if (isValidPieceMove(r, c, row, col, false))
                    return true;
            }
        }
        return false;
    }

    // -------------------- CHECK / CHECKMATE / STALEMATE --------------------
    bool isInCheck(bool whiteKing) const {
        int kr = whiteKing ? whiteKingRow : blackKingRow;
        int kc = whiteKing ? whiteKingCol : blackKingCol;
        return isSquareAttacked(kr, kc, !whiteKing);
    }

    bool hasAnyLegalMove(bool whiteSide) {
        for (int r1 = 0; r1 < 8; r1++) {
            for (int c1 = 0; c1 < 8; c1++) {
                const Piece& p = board[r1][c1];
                if (p.isEmpty() || p.isWhite != whiteSide) continue;
                for (int r2 = 0; r2 < 8; r2++) {
                    for (int c2 = 0; c2 < 8; c2++) {
                        if (r1 == r2 && c1 == c2) continue;
                        if (isValidPieceMove(r1, c1, r2, c2)) {
                            if (!wouldLeaveKingInCheck(r1, c1, r2, c2, whiteSide))
                                return true;
                        }
                    }
                }
            }
        }
        return false;
    }

    bool wouldLeaveKingInCheck(int r1, int c1, int r2, int c2, bool whiteSide) {
        Piece srcBackup = board[r1][c1];
        Piece dstBackup = board[r2][c2];
        int epRow = enPassantTargetRow;
        int epCol = enPassantTargetCol;
        int savedWKR = whiteKingRow, savedWKC = whiteKingCol;
        int savedBKR = blackKingRow, savedBKC = blackKingCol;

        Piece epCapturedBackup;
        int epCapturedRow = -1, epCapturedCol = -1;
        if (srcBackup.type == PAWN && c2 == enPassantTargetCol && r2 == enPassantTargetRow) {
            epCapturedRow = r1;
            epCapturedCol = c2;
            epCapturedBackup = board[r1][c2];
            board[r1][c2] = Piece();
        }

        board[r2][c2] = board[r1][c1];
        board[r1][c1] = Piece();

        if (srcBackup.type == KING) {
            if (whiteSide) { whiteKingRow = r2; whiteKingCol = c2; }
            else           { blackKingRow = r2; blackKingCol = c2; }
        }

        bool inCheck = isInCheck(whiteSide);

        board[r1][c1] = srcBackup;
        board[r2][c2] = dstBackup;
        if (epCapturedRow != -1)
            board[epCapturedRow][epCapturedCol] = epCapturedBackup;

        whiteKingRow = savedWKR; whiteKingCol = savedWKC;
        blackKingRow = savedBKR; blackKingCol = savedBKC;
        enPassantTargetRow = epRow;
        enPassantTargetCol = epCol;

        return inCheck;
    }

    // -------------------- PAWN PROMOTION --------------------
    PieceType handlePromotion(int row, int col) {
        Piece& p = board[row][col];
        if (p.type != PAWN) return NONE;

        int promoRow = p.isWhite ? 7 : 0;
        if (row != promoRow) return NONE;

        std::string colorStr = p.isWhite ? "White" : "Black";
        std::cout << colorStr << " pawn promoted! Choose piece (Q/R/B/N): ";

        char choice;
        while (true) {
            std::cin >> choice;
            std::cin.ignore(10000, '\n');
            choice = toupper(choice);
            if (choice == 'Q') { p.type = QUEEN;  break; }
            if (choice == 'R') { p.type = ROOK;   break; }
            if (choice == 'B') { p.type = BISHOP; break; }
            if (choice == 'N') { p.type = KNIGHT; break; }
            std::cout << "Invalid choice. Enter Q, R, B, or N: ";
        }
        p.hasMoved = true;
        return p.type;
    }

    // -------------------- EXECUTE MOVE --------------------
    std::string executeMove(int r1, int c1, int r2, int c2) {
        Piece& src = board[r1][c1];
        std::string special = "";

        // En passant capture
        if (src.type == PAWN && c2 == enPassantTargetCol && r2 == enPassantTargetRow) {
            board[r1][c2] = Piece();
            special = "en passant";
        }

        // Update en passant target
        enPassantTargetRow = -1;
        enPassantTargetCol = -1;
        if (src.type == PAWN && std::abs(r2 - r1) == 2) {
            enPassantTargetRow = (r1 + r2) / 2;
            enPassantTargetCol = c1;
        }

        // Castling
        if (src.type == KING && std::abs(c2 - c1) == 2) {
            bool kingSide = (c2 > c1);
            int rookFromCol = kingSide ? 7 : 0;
            int rookToCol   = kingSide ? 5 : 3;
            board[r1][rookToCol] = board[r1][rookFromCol];
            board[r1][rookToCol].hasMoved = true;
            board[r1][rookFromCol] = Piece();
            special = kingSide ? "O-O" : "O-O-O";
        }

        // Move the piece
        board[r2][c2] = src;
        board[r2][c2].hasMoved = true;
        board[r1][c1] = Piece();

        // Update king position
        if (board[r2][c2].type == KING) {
            if (board[r2][c2].isWhite) {
                whiteKingRow = r2; whiteKingCol = c2;
            } else {
                blackKingRow = r2; blackKingCol = c2;
            }
        }

        // Promotion
        PieceType promoted = handlePromotion(r2, c2);
        if (promoted != NONE) {
            special = "promotion -> " + getPieceTypeNameTrimmed(promoted);
        }

        return special;
    }

    // -------------------- PARSE INPUT --------------------
    bool parseInput(const std::string& input, int& r1, int& c1, int& r2, int& c2) {
        std::istringstream iss(input);
        int ur1, uc1, ur2, uc2;
        if (!(iss >> ur1 >> uc1 >> ur2 >> uc2)) return false;

        r1 = ur1 - 1;
        c1 = uc1 - 1;
        r2 = ur2 - 1;
        c2 = uc2 - 1;

        if (r1 < 0 || r1 > 7 || c1 < 0 || c1 > 7) return false;
        if (r2 < 0 || r2 > 7 || c2 < 0 || c2 > 7) return false;
        if (r1 == r2 && c1 == c2) return false;

        return true;
    }

public:
    Chess() : whiteTurn(true), gameOver(false),
              enPassantTargetRow(-1), enPassantTargetCol(-1) {
        initBoard();
    }

    void play() {
        std::cout << "=========================================\n";
        std::cout << "       CHESS - Command Line Edition\n";
        std::cout << "=========================================\n";
        std::cout << "Enter moves as: fromRow fromCol toRow toCol\n";
        std::cout << "  (1-indexed, e.g., '2 4 4 4' moves pawn\n";
        std::cout << "   from row 2 col 4 to row 4 col 4)\n";
        std::cout << "Type 'quit' to exit.\n";
        std::cout << "=========================================\n";

        std::cout << "\nChess Board with Pieces (at start)\n";
        printBoard();
        printPieceStatus();

        std::string input;
        while (!gameOver) {
            std::string currentPlayer = whiteTurn ? "White" : "Black";
            std::cout << currentPlayer << "'s turn. Enter move: ";
            std::getline(std::cin, input);

            if (input == "quit" || input == "exit") {
                std::cout << "Game ended by player.\n";
                printMoveHistory();
                return;
            }

            int r1, c1, r2, c2;
            if (!parseInput(input, r1, c1, r2, c2)) {
                std::cout << "[ERROR] Invalid input. Use: fromRow fromCol toRow toCol (1-indexed)\n\n";
                continue;
            }

            if (board[r1][c1].isEmpty()) {
                std::cout << "[ERROR] No piece at (" << (r1 + 1) << ", " << (c1 + 1) << ").\n\n";
                continue;
            }

            if (board[r1][c1].isWhite != whiteTurn) {
                std::cout << "[ERROR] That is not your piece!\n\n";
                continue;
            }

            if (!isValidPieceMove(r1, c1, r2, c2)) {
                std::cout << "[ERROR] Invalid move for "
                          << getPieceTypeNameTrimmed(board[r1][c1].type) << ".\n\n";
                continue;
            }

            if (wouldLeaveKingInCheck(r1, c1, r2, c2, whiteTurn)) {
                std::cout << "[ERROR] That move leaves your King in check!\n\n";
                continue;
            }

            // ---- Valid move ----
            std::string pieceName = getPieceTypeNameTrimmed(board[r1][c1].type);

            std::string special = executeMove(r1, c1, r2, c2);

            // Record the move
            MoveRecord record;
            record.pieceName = pieceName;
            record.fromRow = r1 + 1;
            record.fromCol = c1 + 1;
            record.toRow = r2 + 1;
            record.toCol = c2 + 1;
            record.special = special;

            if (whiteTurn)
                whiteMoves.push_back(record);
            else
                blackMoves.push_back(record);

            // Print move announcement
            std::cout << "\n" << currentPlayer << " moves "
                      << getPieceTypeName(board[r2][c2].type)
                      << " from (" << (r1 + 1) << ", " << (c1 + 1)
                      << ") to (" << (r2 + 1) << ", " << (c2 + 1) << ")";
            if (!special.empty())
                std::cout << "  [" << special << "]";
            std::cout << "\n";

            printBoard();
            printPieceStatus();
            //printMoveHistory();

            // ---- Post-move checks ----
            bool opponentWhite = !whiteTurn;
            bool opponentInCheck = isInCheck(opponentWhite);
            bool opponentHasMoves = hasAnyLegalMove(opponentWhite);

            if (opponentInCheck && !opponentHasMoves) {
                std::cout << "=========================================\n";
                std::cout << "              CHECKMATE!\n";
                std::cout << "        " << currentPlayer << " wins the game!\n";
                std::cout << "=========================================\n";
                gameOver = true;
                winner = currentPlayer;
                printMoveHistory();
            } else if (!opponentInCheck && !opponentHasMoves) {
                std::cout << "=========================================\n";
                std::cout << "              STALEMATE!\n";
                std::cout << "          The game is a draw.\n";
                std::cout << "=========================================\n";
                gameOver = true;
                printMoveHistory();
            } else if (opponentInCheck) {
                std::string oppName = opponentWhite ? "White" : "Black";
                std::cout << ">>> " << oppName << " is in CHECK! <<<\n\n";
            }

            whiteTurn = !whiteTurn;
        }
    }
};

// ======================== MAIN ========================
int main() {
    Chess game;
    game.play();
    return 0;
}