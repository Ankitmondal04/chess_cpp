# Chess - Command Line Edition

A fully featured two-player chess game built entirely in C++ for the terminal. No external libraries, no GUIs, no emojis — just pure CLI chess with complete rule enforcement.

---

## Table of Contents

- [Features](#features)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Compilation](#compilation)
  - [Running the Game](#running-the-game)
- [How to Play](#how-to-play)
  - [Input Format](#input-format)
  - [Board Layout](#board-layout)
  - [Example Moves](#example-moves)
- [Game Rules Implemented](#game-rules-implemented)
- [Display Components](#display-components)
  - [Board](#board)
  - [Piece Status (Side by Side)](#piece-status-side-by-side)
  - [Move History (Side by Side)](#move-history-side-by-side)
- [Code Structure](#code-structure)
- [Sample Gameplay](#sample-gameplay)
- [Quitting the Game](#quitting-the-game)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Features

- **Complete chess rules** — All standard moves, captures, and special moves enforced
- **Castling** — Both king-side (`O-O`) and queen-side (`O-O-O`) with full validation
- **En Passant** — Tracked per turn and executed correctly
- **Pawn Promotion** — Choose from Queen, Rook, Bishop, or Knight on reaching the last rank
- **Check Detection** — Warns the player when their king is in check
- **Checkmate Detection** — Ends the game with a winner announcement
- **Stalemate Detection** — Ends the game as a draw when no legal moves exist
- **Illegal Move Prevention** — Cannot make a move that leaves your own king in check
- **Side-by-Side Piece Status** — White and Black pieces displayed in parallel columns
- **Side-by-Side Move History** — Full numbered move log printed after every turn and at game end
- **Clean ASCII Board** — No emojis, no Unicode — works in any terminal

---

## Getting Started

### Prerequisites

- A C++ compiler supporting **C++11** or later
  - `g++` (GCC)
  - `clang++`
  - MSVC (Visual Studio)

### Compilation

```bash
g++ -o chess chess.cpp -std=c++11
```

Or with clang:

```bash
clang++ -o chess chess.cpp -std=c++11
```

On Windows with MSVC:

```bash
cl /EHsc /std:c++11 chess.cpp
```

### Running the Game

```bash
./chess
```

On Windows:

```bash
chess.exe
```

---

## How to Play

### Input Format

Moves are entered as **four space-separated numbers** (1-indexed):

```
fromRow fromCol toRow toCol
```

The game internally converts these to 0-indexed coordinates. You always interact using **1-indexed** values.

| Input | Meaning |
|---|---|
| `2 4 4 4` | Move piece at row 2, col 4 to row 4, col 4 |
| `1 7 3 6` | Move piece at row 1, col 7 to row 3, col 6 |
| `quit` | Exit the game and print move history |

### Board Layout

The board is displayed with **rows 1-8** (top to bottom) and **columns 1-8** (left to right):

```
     1.     2.     3.     4.     5.     6.     7.     8.
   ______ ______ ______ ______ ______ ______ ______ ______
  |      |      |      |      |      |      |      |      |
1.| wR   | wN   | wB   | wQ   | wK   | wB   | wN   | wR   |
  |______|______|______|______|______|______|______|______|
   ______ ______ ______ ______ ______ ______ ______ ______
  |      |      |      |      |      |      |      |      |
2.| wP   | wP   | wP   | wP   | wP   | wP   | wP   | wP   |
  |______|______|______|______|______|______|______|______|
```

- `w` = White piece
- `b` = Black piece
- `P` = Pawn, `R` = Rook, `N` = Knight, `B` = Bishop, `Q` = Queen, `K` = King

### Starting Position

| Row | Contents |
|---|---|
| **1** | White: Rook, Knight, Bishop, Queen, King, Bishop, Knight, Rook |
| **2** | White: 8 Pawns |
| **3-6** | Empty |
| **7** | Black: 8 Pawns |
| **8** | Black: Rook, Knight, Bishop, Queen, King, Bishop, Knight, Rook |

### Example Moves

```
White's turn. Enter move: 2 5 4 5      (White pawn e2 -> e4)
Black's turn. Enter move: 7 5 5 5      (Black pawn e7 -> e5)
White's turn. Enter move: 1 7 3 6      (White knight g1 -> f3)
Black's turn. Enter move: 8 2 6 3      (Black knight b8 -> c6)
White's turn. Enter move: 1 6 4 3      (White bishop f1 -> c4)
```

---

## Game Rules Implemented

### Standard Piece Movement

| Piece | Movement Rules |
|---|---|
| **Pawn** | 1 square forward, 2 squares from starting row, diagonal capture |
| **Rook** | Any number of squares horizontally or vertically |
| **Knight** | L-shape (2+1), can jump over pieces |
| **Bishop** | Any number of squares diagonally |
| **Queen** | Combination of Rook and Bishop |
| **King** | 1 square in any direction |

### Special Moves

| Move | Description | Validation |
|---|---|---|
| **Castling (King-side)** | King moves 2 squares toward rook, rook jumps to other side | Neither piece has moved, path clear, king not in/through/into check |
| **Castling (Queen-side)** | Same as above, opposite direction | Same conditions as king-side |
| **En Passant** | Pawn captures opponent pawn that just moved 2 squares | Only valid on the immediately following turn |
| **Pawn Promotion** | Pawn reaching the last rank promotes | Player chooses Queen (Q), Rook (R), Bishop (B), or Knight (N) |

### Game-Ending Conditions

| Condition | Result |
|---|---|
| **Checkmate** | Opponent's king is in check with no legal moves — current player wins |
| **Stalemate** | Opponent's king is NOT in check but has no legal moves — draw |

### Safety Checks

- You **cannot** move a piece if it would leave your own king in check
- You **cannot** castle through check, out of check, or into check
- You **cannot** move your opponent's pieces
- You **cannot** capture your own pieces

---

## Display Components

### Board

Printed after every move with separated row borders for clarity:

```
     1.     2.     3.     4.     5.     6.     7.     8.
   ______ ______ ______ ______ ______ ______ ______ ______
  |      |      |      |      |      |      |      |      |
4.|      |      |      | wP   |      |      |      |      |
  |______|______|______|______|______|______|______|______|
```

### Piece Status (Side by Side)

White and Black pieces are displayed in parallel columns with position and moved status:

```
--- White Pieces ---                  | --- Black Pieces ---
--------------------------------------+--------------------------------------
  Rook   at (1, 1)                    |   Pawn   at (7, 1)
  Knight at (1, 2)                    |   Pawn   at (7, 2)
  Bishop at (1, 3)                    |   Pawn   at (7, 3)
  Queen  at (1, 4)                    |   Queen  at (8, 4)
  King   at (1, 5)                    |   King   at (8, 5)
  Pawn   at (4, 4) [moved]           |   Rook   at (8, 8)
--------------------------------------+--------------------------------------
```

### Move History (Side by Side)

Numbered move log with special move annotations, printed after every turn and on quit:

```
========================================================================
                           MOVE HISTORY
========================================================================
 No. | White                              | Black
-----+------------------------------------+------------------------------------
   1 | Pawn (2, 4) -> (4, 4)             | Pawn (7, 5) -> (5, 5)
   2 | Knight (1, 7) -> (3, 6)           | Knight (8, 2) -> (6, 3)
   3 | King (1, 5) -> (1, 7) [O-O]      |
========================================================================
```

Special move tags in history:
- `[O-O]` — King-side castling
- `[O-O-O]` — Queen-side castling
- `[en passant]` — En passant capture
- `[promotion -> Queen]` — Pawn promotion (with chosen piece)

---

## Code Structure

```
chess.cpp
│
├── enum PieceType          — PAWN, BISHOP, KNIGHT, ROOK, QUEEN, KING, NONE
│
├── struct Piece            — Color, type, hasMoved flag, display label
│
├── struct MoveRecord       — Stores piece name, from/to coordinates, special tag
│
└── class Chess
    │
    ├── Private Members
    │   ├── board[8][8]             — 2D vector of Piece objects
    │   ├── whiteTurn               — Turn tracker
    │   ├── gameOver / winner       — Game state
    │   ├── enPassantTargetRow/Col  — En passant tracking
    │   ├── whiteKingRow/Col        — White king position cache
    │   ├── blackKingRow/Col        — Black king position cache
    │   └── whiteMoves / blackMoves — Move history vectors
    │
    ├── Board Setup
    │   └── initBoard()             — Places all 32 pieces in starting positions
    │
    ├── Display
    │   ├── printBoard()            — ASCII board with separated row borders
    │   ├── printPieceStatus()      — Side-by-side White/Black piece listing
    │   └── printMoveHistory()      — Side-by-side numbered move log
    │
    ├── Movement Validation
    │   ├── isValidPieceMove()      — Per-piece movement rules
    │   ├── isPathClearStraight()   — Validates rook/queen straight paths
    │   ├── isPathClearDiagonal()   — Validates bishop/queen diagonal paths
    │   └── canCastle()             — Full castling validation
    │
    ├── Check / Mate Detection
    │   ├── isSquareAttacked()      — Tests if a square is under attack
    │   ├── isInCheck()             — Tests if a king is in check
    │   ├── hasAnyLegalMove()       — Tests if a side has any legal move
    │   └── wouldLeaveKingInCheck() — Simulates move and checks safety
    │
    ├── Move Execution
    │   ├── executeMove()           — Applies the move, handles specials
    │   └── handlePromotion()       — Prompts for promotion choice
    │
    ├── Input
    │   └── parseInput()            — Parses "r1 c1 r2 c2" and converts to 0-indexed
    │
    └── Public
        └── play()                  — Main game loop
```

---

## Sample Gameplay

```
=========================================
       CHESS - Command Line Edition
=========================================
Enter moves as: fromRow fromCol toRow toCol
  (1-indexed, e.g., '2 4 4 4' moves pawn
   from row 2 col 4 to row 4 col 4)
Type 'quit' to exit.
=========================================

Chess Board with Pieces (at start)

     1.     2.     3.     4.     5.     6.     7.     8.
   ______ ______ ______ ______ ______ ______ ______ ______
  |      |      |      |      |      |      |      |      |
1.| wR   | wN   | wB   | wQ   | wK   | wB   | wN   | wR   |
  |______|______|______|______|______|______|______|______|
   ...

White's turn. Enter move: 2 5 4 5

White moves Pawn   from (2, 5) to (4, 5)

     1.     2.     3.     4.     5.     6.     7.     8.
   ...

Black's turn. Enter move: 7 5 5 5

Black moves Pawn   from (7, 5) to (5, 5)

     1.     2.     3.     4.     5.     6.     7.     8.
   ...

========================================================================
                           MOVE HISTORY
========================================================================
 No. | White                              | Black
-----+------------------------------------+------------------------------------
   1 | Pawn (2, 5) -> (4, 5)             | Pawn (7, 5) -> (5, 5)
========================================================================
```

---

## Quitting the Game

Type `quit` or `exit` at any point during your turn. The game will:

1. Print a "Game ended by player" message
2. Display the **full move history** of all moves played so far
3. Exit gracefully

---

## Future Improvements

- [ ] Move timer / clock for each player
- [ ] Algebraic notation input (e.g., `e2e4`, `Nf3`)
- [ ] Move undo / take-back support
- [ ] Draw by repetition (threefold repetition rule)
- [ ] Draw by fifty-move rule
- [ ] Draw by insufficient material
- [ ] Save / load game state to file
- [ ] Single-player mode with AI opponent
- [ ] Board color highlighting (ANSI terminal colors)
- [ ] Move suggestion / hint system

---

