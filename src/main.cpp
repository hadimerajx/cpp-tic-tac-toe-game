#include <cstdlib>
#include <ctime>
#include <iostream>
#include "ai.h"
#include "game.h"
#include "input.h"
#include "score.h"

const char SCORE_FILE[] = "scores.txt";

void showInstructions() {
    std::cout << "\n--- HOW TO PLAY ---\n"
              << "1. The board has 9 cells, numbered 1 to 9.\n"
              << "2. On your turn, type the number of an empty cell.\n"
              << "3. Get three symbols in a row, column or diagonal to win.\n"
              << "4. If all cells fill with no winner, it is a draw.\n"
              << "5. Type 0 during a game to quit it (no score is recorded).\n"
              << "In Computer mode you are X and the computer is O.\n";
}

// Plays one round. Returns false if a player quit before it finished.
bool playRound(Scoreboard& scores, bool vsComputer, bool hard, char firstTurn) {
    Board board;
    initBoard(board);
    char turn = firstTurn;

    while (true) {
        displayBoard(board);

        if (vsComputer && turn == 'O') {
            int move = hard ? getBestMove(board, 'O', 'X') : getRandomMove(board);
            makeMove(board, move, turn);
            std::cout << "Computer chooses " << move << ".\n";
        } else {
            std::cout << "Player " << turn << "'s turn.\n";
            int move = readChoice("Choose a cell (1-9, 0 to quit): ", 0, 9);
            if (move == 0) {
                return false;
            }
            if (!makeMove(board, move, turn)) {
                std::cout << "That cell is already taken. Try again.\n";
                continue;       // same player tries again
            }
        }

        char winner = checkWinner(board);
        if (winner != EMPTY || isBoardFull(board)) {
            displayBoard(board);
            if (winner == EMPTY) {
                std::cout << "It's a draw!\n";
            } else if (vsComputer) {
                std::cout << (winner == 'X' ? "You win!\n" : "Computer wins!\n");
            } else {
                std::cout << "Player " << winner << " wins!\n";
            }
            recordResult(scores, vsComputer, winner);
            if (!saveScores(scores, SCORE_FILE)) {
                std::cout << "Warning: could not save scores.\n";
            }
            return true;
        }
        turn = (turn == 'X') ? 'O' : 'X';
    }
}

// Sets up a mode and repeats rounds while the player wants to restart.
void playGame(Scoreboard& scores, bool vsComputer) {
    bool hard = true;
    char firstTurn = 'X';

    if (vsComputer) {
        hard = readChoice("\nDifficulty: 1) Easy  2) Hard : ", 1, 2) == 2;
        if (readChoice("Who moves first: 1) You  2) Computer : ", 1, 2) == 2) {
            firstTurn = 'O';
        }
    }

    while (playRound(scores, vsComputer, hard, firstTurn)) {
        displayScores(scores);
        if (readChoice("1) Restart  2) Main menu : ", 1, 2) == 2) {
            break;
        }
    }
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    Scoreboard scores;
    loadScores(scores, SCORE_FILE);

    int choice = 0;
    do {
        std::cout << "\n===== TIC TAC TOE =====\n"
                  << "1. Player vs Player\n"
                  << "2. Player vs Computer\n"
                  << "3. Scoreboard\n"
                  << "4. Reset scores\n"
                  << "5. Instructions\n"
                  << "6. Exit\n";
        choice = readChoice("Enter your choice: ", 1, 6);

        switch (choice) {
            case 1: playGame(scores, false); break;
            case 2: playGame(scores, true); break;
            case 3: displayScores(scores); break;
            case 4:
                if (readChoice("Reset all scores? 1) Yes  2) No : ", 1, 2) == 1) {
                    resetScores(scores);
                    if (saveScores(scores, SCORE_FILE)) {
                        std::cout << "Scores reset.\n";
                    } else {
                        std::cout << "Warning: could not save scores.\n";
                    }
                }
                break;
            case 5: showInstructions(); break;
            case 6: std::cout << "Thanks for playing!\n"; break;
        }
    } while (choice != 6);

    return 0;
}
