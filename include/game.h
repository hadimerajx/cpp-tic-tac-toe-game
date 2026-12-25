#ifndef GAME_H
#define GAME_H

const int SIZE = 3;
const char EMPTY = ' ';

// The 3x3 board is stored inside a structure.
struct Board {
    char cells[SIZE][SIZE];
};

void initBoard(Board& board);
void displayBoard(const Board& board);
bool makeMove(Board& board, int position, char symbol);
char checkWinner(const Board& board);
bool isBoardFull(const Board& board);

#endif
