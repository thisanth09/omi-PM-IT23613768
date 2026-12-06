#ifndef FILE_H
#define FILE_H

#include <stdio.h>

#include "cards.h"

FILE *openGameLog(void);
void logMessage(FILE *logFile, const char *message);
int writePartnerCards(const Player *partner);
int removePartnerCardFromFile(Card card);

#endif
