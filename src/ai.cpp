#include <cstdlib>
#include "ai.h"

// Gives a score to the current board, assuming both sides play perfectly.
// Positive: good for the computer. Negative: good for the human. Zero: draw.
int minimax(Board& board, char turn, char computer, char human, int depth) {
    char winner = checkWinner(board);
    if (winner == computer) {
        return 10 - depth;      // a faster win is better
    }
    if (winner == human) {
        return depth - 10;      // a slower loss is better
    }
    if (isBoardFull(board)) {
        return 0;
    }

    bool computerTurn = (turn == computer);
    int best = computerTurn ? -100 : 100;
    char next = computerTurn ? human : computer;

    for (int position = 1; position <= SIZE * SIZE; position++) {
        if (makeMove(board, position, turn)) {
            int score = minimax(board, next, computer, human, depth + 1);
            board.cells[(position - 1) / SIZE][(position - 1) % SIZE] = EMPTY;  // undo
            if (computerTurn ? score > best : score < best) {
                best = score;
            }
        }
    }
    return best;
}

// Tries every free cell and returns the one with the highest score.
// The board is passed by value, so the real board is never changed.
int getBestMove(Board board, char computer, char human) {
    int bestScore = -100;
    int bestPosition = 0;       // 0 means no free cell

    for (int position = 1; position <= SIZE * SIZE; position++) {
        if (makeMove(board, position, computer)) {
            int score = minimax(board, human, computer, human, 1);
            board.cells[(position - 1) / SIZE][(position - 1) % SIZE] = EMPTY;
            if (score > bestScore) {
                bestScore = score;
                bestPosition = position;
            }
        }
    }
    return bestPosition;
}

// Easy level: pick any free cell at random.
int getRandomMove(const Board& board) {
    int freeCells[SIZE * SIZE];
    int count = 0;

    for (int position = 1; position <= SIZE * SIZE; position++) {
        if (board.cells[(position - 1) / SIZE][(position - 1) % SIZE] == EMPTY) {
            freeCells[count] = position;
            count++;
        }
    }
    if (count == 0) {
        return 0;
    }
    return freeCells[std::rand() % count];
}
