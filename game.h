#ifndef GAME_H
#define GAME_H

#include "cards.h"

int trickWinner(const Card trickCards[], const int trickPlayers[],
                int ledSuit, int trumpSuit);
int scoreDeal(int team1Tricks, int team2Tricks, int trumpTeam,
              int specialDeal, int *team1Score, int *team2Score);

#endif
