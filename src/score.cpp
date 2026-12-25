#include <fstream>
#include <iostream>
#include "score.h"

void resetScores(Scoreboard& scores) {
    scores.xWins = 0;
    scores.oWins = 0;
    scores.pvpDraws = 0;
    scores.humanWins = 0;
    scores.computerWins = 0;
    scores.pvcDraws = 0;
}

// winner is 'X', 'O' or ' ' (draw). Against the computer, the human is X.
void recordResult(Scoreboard& scores, bool vsComputer, char winner) {
    int* counter = nullptr;     // will point to the score to increase

    if (winner == 'X') {
        counter = vsComputer ? &scores.humanWins : &scores.xWins;
    } else if (winner == 'O') {
        counter = vsComputer ? &scores.computerWins : &scores.oWins;
    } else {
        counter = vsComputer ? &scores.pvcDraws : &scores.pvpDraws;
    }
    (*counter)++;
}

// Reads six numbers. If the file is missing or damaged, scores become zero.
bool loadScores(Scoreboard& scores, const std::string& fileName) {
    resetScores(scores);
    std::ifstream file(fileName.c_str());
    if (!file) {
        return false;
    }

    Scoreboard temp;
    if (!(file >> temp.xWins >> temp.oWins >> temp.pvpDraws
               >> temp.humanWins >> temp.computerWins >> temp.pvcDraws)) {
        return false;
    }
    if (temp.xWins < 0 || temp.oWins < 0 || temp.pvpDraws < 0 ||
        temp.humanWins < 0 || temp.computerWins < 0 || temp.pvcDraws < 0) {
        return false;
    }
    scores = temp;
    return true;
}

bool saveScores(const Scoreboard& scores, const std::string& fileName) {
    std::ofstream file(fileName.c_str());
    if (!file) {
        return false;
    }
    file << scores.xWins << " " << scores.oWins << " " << scores.pvpDraws << " "
         << scores.humanWins << " " << scores.computerWins << " "
         << scores.pvcDraws << "\n";
    file.close();
    return !file.fail();
}

void displayScores(const Scoreboard& scores) {
    std::cout << "\n========== SCOREBOARD ==========\n"
              << "Player vs Player\n"
              << "  X wins: " << scores.xWins << "\n"
              << "  O wins: " << scores.oWins << "\n"
              << "  Draws : " << scores.pvpDraws << "\n"
              << "Player vs Computer\n"
              << "  Your wins    : " << scores.humanWins << "\n"
              << "  Computer wins: " << scores.computerWins << "\n"
              << "  Draws        : " << scores.pvcDraws << "\n"
              << "================================\n";
}
