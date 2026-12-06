#ifndef COMPUTER_H
#define COMPUTER_H

#include "cards.h"

int selectTrumpSuit(void);
int selectHumanCard(const Player *player, int ledSuit);
int selectPartnerCard(const Player *player, int ledSuit,
                      const Card trickCards[], const int trickPlayers[],
                      int trickCount, int trumpSuit);
int selectOpponentCard(const Player *player, int ledSuit,
                       const Card trickCards[], const int trickPlayers[],
                       int trickCount, int trumpSuit);

#endif
