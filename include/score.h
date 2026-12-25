#ifndef SCORE_H
#define SCORE_H

#include <string>

struct Scoreboard {
    int xWins;         // Player vs Player
    int oWins;
    int pvpDraws;
    int humanWins;     // Player vs Computer
    int computerWins;
    int pvcDraws;
};

void resetScores(Scoreboard& scores);
void recordResult(Scoreboard& scores, bool vsComputer, char winner);
bool loadScores(Scoreboard& scores, const std::string& fileName);
bool saveScores(const Scoreboard& scores, const std::string& fileName);
void displayScores(const Scoreboard& scores);

#endif
