# Chess_CPP: High-Performance Command Line Chess Engine

A lightweight, high-performance Command Line Interface (CLI) chess engine and game written in modern C++. Designed for speed, portability, and a pure terminal-based experience.

---

## Table of Contents

- [Features](#features)
- [Getting Started](#getting-started)
  - [Prerequisites](#prerequisites)
  - [Building](#building)
  - [Running](#running)
- [How to Play](#how-to-play)
  - [Input Format](#input-format)
  - [Board Layout & Example Moves](#board-layout--example-moves)
- [Implemented Rules](#implemented-rules)
- [Display & Interface](#display--interface)
- [Code Structure](#code-structure)
- [Sample Gameplay](#sample-gameplay)
- [Quitting/Exiting](#quittingexiting)
- [Planned Improvements](#planned-improvements)
- [License](#license)

---

## Features

- **Full Chess Rules**: All movements, captures, and special moves (castling, en passant, pawn promotions) implemented.
- **Robust Move Validation**: Illegal moves are prevented, including those exposing your king to check.
- **Real Terminal Experience**: Clean ASCII board and interface—no emojis or Unicode required.
- **Move History & Status**: Side-by-side display of piece status and move logs.
- **Game End Detection**: Check, checkmate, and stalemate recognized and announced.
- **Simple Command Line UX**: Easy 1-indexed number input system.
- **Portable Code**: Pure C++11 standard, works with all major compilers and operating systems.

---

## Getting Started

### Prerequisites

- A C++ compiler supporting **C++11** or later:
    - GCC (`g++`)
    - Clang (`clang++`)
    - MSVC (Visual Studio)

### Building

Compile with your preferred compiler:

```bash
g++ -o chess chess.cpp -std=c++11
# or
clang++ -o chess chess.cpp -std=c++11
```
Windows (MSVC):
```bash
cl /EHsc /std:c++11 chess.cpp
```

### Running

```bash
./chess
```
Windows:
```bash
chess.exe
```

---

## How to Play

### Input Format

Moves are entered as **four space-separated numbers** (all 1-indexed):

```
fromRow fromCol toRow toCol
```
Examples:
- `2 4 4 4` moves piece at 2,4 to 4,4 (white pawn e2 to e4)
- `1 7 3 6` moves white knight from g1 to f3

Type `quit` or `exit` at any time to end the game and display the move history.

### Board Layout & Example Moves

The 8x8 board uses this (partial) ASCII format:

```
     1.     2.     3.     4.     5.     6.     7.     8.
   ______ ______ ______ ______ ______ ______ ______ ______
  |      |      |      |      |      |      |      |      |
1.| wR   | wN   | wB   | wQ   | wK   | wB   | wN   | wR   |
  |______|______|______|______|______|______|______|______|
```
Abbreviations: w=White, b=Black, P=Pawn, R=Rook, N=Knight, B=Bishop, Q=Queen, K=King.

---

## Implemented Rules

- **Standard Piece Movement**
  - Pawns: 1 or 2 squares forward, diagonal captures
  - Rooks, Bishops, Queens: unlimited per path rules
  - Knights: L-shape movement, can jump over pieces
  - King: 1 square any direction
- **Special Moves**
  - Both sides castling (K/Q-side), fully validated
  - En passant (tracked per turn)
  - Pawn promotion (choice of Q/R/B/N)
- **Endgame Detection**
  - Checkmate, stalemate, and check
- **Game Safety**
  - No moving into check; illegal moves prevented

---

## Display & Interface

- **Board**: Refreshed after every turn, clear row/column markers.
- **Piece Status**: Side-by-side listing by color.
- **Move History**: Clear, numbered log with annotations for special moves.
- **Sample Display**
  ```
  --- White Pieces ---        | --- Black Pieces ---
  Rook at (1,1)              | Pawn at (7,1)
  ...
  ```
  ```
  ========================================================================
                                MOVE HISTORY
  ========================================================================
   No. | White                        | Black
  -----+------------------------------+------------------------------
     1 | Pawn (2,4) → (4,4)           | Pawn (7,5) → (5,5)
  ========================================================================
  ```

---

## Code Structure

- **chess.cpp**
    - `enum PieceType` (PAWN, BISHOP, etc.)
    - `struct Piece` (color, type, moved flag, label)
    - `class Chess`
      - Board state, turn tracker, all move/process logic, display helpers, input parsing
    - See in-file comments for function and class descriptions.

---

## Sample Gameplay

```text
=========================================
       CHESS - Command Line Edition
=========================================
Enter moves as: fromRow fromCol toRow toCol (1-indexed, e.g., '2 4 4 4')
Type 'quit' to exit.
=========================================

White's turn. Enter move: 2 5 4 5
White moves Pawn from (2, 5) to (4, 5)

Black's turn. Enter move: 7 5 5 5
...
```

---

## Quitting/Exiting

Type `quit` or `exit` to end the game. The final move log is automatically displayed and the program will quit gracefully.

---

## Planned Improvements

- [ ] Move timer/clock for each player
- [ ] Support for algebraic notation (e.g., `e2e4`)
- [ ] Move undo/take-back
- [ ] Draw by repetition and 50-move rule
- [ ] Save/load game state
- [ ] Single-player AI opponent
- [ ] Terminal board highlights (color)
- [ ] Move hints/suggestions


**Enjoy playing classical chess in your terminal, powered by modern C++!**
