#ifndef AI_H
#define AI_H

#include "game.h"

int minimax(Board& board, char turn, char computer, char human, int depth);
int getBestMove(Board board, char computer, char human);
int getRandomMove(const Board& board);

#endif
