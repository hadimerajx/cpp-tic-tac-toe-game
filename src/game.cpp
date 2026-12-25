#include <iostream>
#include "game.h"

// Fill every cell with a space.
void initBoard(Board& board) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            board.cells[row][col] = EMPTY;
        }
    }
}

// Print the board. Empty cells show their position number (1-9).
void displayBoard(const Board& board) {
    std::cout << "\n";
    for (int row = 0; row < SIZE; row++) {
        std::cout << "   ";
        for (int col = 0; col < SIZE; col++) {
            char value = board.cells[row][col];
            if (value == EMPTY) {
                value = static_cast<char>('1' + row * SIZE + col);
            }
            std::cout << " " << value << " ";
            if (col < SIZE - 1) {
                std::cout << "|";
            }
        }
        std::cout << "\n";
        if (row < SIZE - 1) {
            std::cout << "   ---+---+---\n";
        }
    }
    std::cout << "\n";
}

// Place a symbol at position 1-9. Returns false if the move is not allowed.
bool makeMove(Board& board, int position, char symbol) {
    if (position < 1 || position > SIZE * SIZE) {
        return false;
    }
    int row = (position - 1) / SIZE;
    int col = (position - 1) % SIZE;
    if (board.cells[row][col] != EMPTY) {
        return false;
    }
    board.cells[row][col] = symbol;
    return true;
}

// Returns 'X' or 'O' if that symbol has three in a line, otherwise EMPTY.
char checkWinner(const Board& board) {
    const char (*c)[SIZE] = board.cells;   // pointer to the first row

    for (int i = 0; i < SIZE; i++) {
        if (c[i][0] != EMPTY && c[i][0] == c[i][1] && c[i][1] == c[i][2]) {
            return c[i][0];                // row i
        }
        if (c[0][i] != EMPTY && c[0][i] == c[1][i] && c[1][i] == c[2][i]) {
            return c[0][i];                // column i
        }
    }
    if (c[1][1] != EMPTY) {
        if (c[0][0] == c[1][1] && c[1][1] == c[2][2]) {
            return c[1][1];                // main diagonal
        }
        if (c[0][2] == c[1][1] && c[1][1] == c[2][0]) {
            return c[1][1];                // other diagonal
        }
    }
    return EMPTY;
}

bool isBoardFull(const Board& board) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board.cells[row][col] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}
