#include <cstdio>
#include <iostream>
#include "ai.h"
#include "input.h"
#include "score.h"

int failures = 0;
int checks = 0;
int games = 0;
int losses = 0;

void check(bool condition, const char* name) {
    checks++;
    if (!condition) {
        failures++;
        std::cout << "FAIL: " << name << "\n";
    }
}

// Try every possible human move against the hard computer.
void explore(Board board, char turn) {
    char winner = checkWinner(board);
    if (winner != EMPTY || isBoardFull(board)) {
        games++;
        if (winner == 'X') losses++;
        return;
    }
    if (turn == 'O') {
        makeMove(board, getBestMove(board, 'O', 'X'), 'O');
        explore(board, 'X');
        return;
    }
    for (int p = 1; p <= 9; p++) {
        Board copy = board;
        if (makeMove(copy, p, 'X')) explore(copy, 'O');
    }
}

int main() {
    const int lines[8][3] = {{1,2,3},{4,5,6},{7,8,9},{1,4,7},
                             {2,5,8},{3,6,9},{1,5,9},{3,5,7}};
    const char symbols[2] = {'X', 'O'};
    Board b;
    for (int s = 0; s < 2; s++) {
        for (int i = 0; i < 8; i++) {
            initBoard(b);
            for (int j = 0; j < 3; j++) makeMove(b, lines[i][j], symbols[s]);
            check(checkWinner(b) == symbols[s], "winning line");
        }
    }

    initBoard(b);
    check(checkWinner(b) == EMPTY && !isBoardFull(b), "empty board");
    const char draw[] = "XOXXOOOXX";
    for (int p = 1; p <= 9; p++) makeMove(b, p, draw[p - 1]);
    check(isBoardFull(b) && checkWinner(b) == EMPTY, "draw");
    check(!makeMove(b, 1, 'O'), "occupied cell");
    check(!makeMove(b, 0, 'O') && !makeMove(b, 10, 'O'), "out of range");
    check(getRandomMove(b) == 0, "random move on full board");

    int n = 0;
    check(parseNumber(" 5 ", n) && n == 5, "number with spaces");
    const char* bad[] = {"", "abc", "5abc", "1.5", "1 2", "99999999999"};
    for (int i = 0; i < 6; i++) check(!parseNumber(bad[i], n), "bad input");

    Scoreboard a, c;
    resetScores(a);
    recordResult(a, false, 'X');
    recordResult(a, false, 'O');
    recordResult(a, false, EMPTY);
    recordResult(a, true, 'X');
    recordResult(a, true, 'O');
    recordResult(a, true, EMPTY);
    check(saveScores(a, "test_scores.txt"), "save");
    check(loadScores(c, "test_scores.txt"), "load");
    check(c.xWins == 1 && c.oWins == 1 && c.pvpDraws == 1 && c.humanWins == 1 &&
          c.computerWins == 1 && c.pvcDraws == 1, "round trip");
    std::FILE* f = std::fopen("test_scores.txt", "w");
    std::fputs("1 2 broken", f);
    std::fclose(f);
    check(!loadScores(c, "test_scores.txt") && c.xWins == 0, "damaged file");
    std::remove("test_scores.txt");
    check(!loadScores(c, "test_scores.txt"), "missing file");

    initBoard(b);
    explore(b, 'X');
    explore(b, 'O');
    check(losses == 0, "hard computer never loses");

    std::cout << checks - failures << "/" << checks << " checks passed. "
              << games << " AI games explored, " << losses << " AI losses.\n";
    return failures == 0 ? 0 : 1;
}
