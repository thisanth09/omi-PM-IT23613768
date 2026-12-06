#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "cards.h"
#include "computer.h"
#include "file.h"
#include "game.h"

static void logAndPrint(FILE *logFile, const char *message) {
    printf("%s\n", message);
    logMessage(logFile, message);
}

int main(void) {
    int team1Score = 0;
    int team2Score = 0;
    int dealNumber = 1;
    int trumpSelector = 0;
    int specialDeal = 0;
    FILE *logFile;
    char finalMessage[100];

    srand((unsigned int)time(NULL));
    logFile = openGameLog();
    if (logFile == NULL) {
        return 1;
    }

    logAndPrint(logFile, "=== Omi match started ===");

    while (team1Score < 10 && team2Score < 10) {
        Card deck[DECK_SIZE];
        Player players[PLAYER_COUNT] = {0};
        int nextCard = 0;
        int trumpSuit;
        int trumpTeam;
        int leadPlayer;
        int team1Tricks = 0;
        int team2Tricks = 0;
        int trick;
        char message[200];

        initializeDeck(deck);
        shuffleDeck(deck);
        dealFirstFour(deck, &nextCard, players);

        sprintf(message, "\n===== Deal %d =====", dealNumber);
        logAndPrint(logFile, message);

        if (dealNumber == 1) {
            printf("You select the trump suit for the first deal.\n");
            trumpSuit = selectTrumpSuit();
            if (trumpSuit == -1) {
                logAndPrint(logFile, "Match stopped: no trump selection was entered.");
                fclose(logFile);
                return 1;
            }
            trumpSelector = 0;
        } else if (trumpSelector == 0) {
            trumpSuit = selectTrumpSuit();
            if (trumpSuit == -1) {
                logAndPrint(logFile, "Match stopped: no trump selection was entered.");
                fclose(logFile);
                return 1;
            }
            printf("You selected trump: %s\n", suitNames[trumpSuit]);
        } else {
            trumpSuit = rand() % SUIT_COUNT;
            printf("%s selected trump: %s\n",
                   playerNames[trumpSelector], suitNames[trumpSuit]);
        }

        trumpTeam = (trumpSelector == 0 || trumpSelector == 2) ? 1 : 2;
        leadPlayer = trumpSelector;

        sprintf(message, "Trump selector: %s; trump suit: %s.",
                playerNames[trumpSelector], suitNames[trumpSuit]);
        logMessage(logFile, message);
        printf("Trump suit: %s\n", suitNames[trumpSuit]);

        while (nextCard < DECK_SIZE) {
            int player;
            for (player = 0;
                 player < PLAYER_COUNT && nextCard < DECK_SIZE;
                 player++) {
                dealCard(deck, &nextCard, &players[player]);
            }
        }

        if (!writePartnerCards(&players[2])) {
            logMessage(logFile, "Warning: partner card file could not be updated.");
        }

        for (trick = 0; trick < HAND_SIZE; trick++) {
            Card trickCards[PLAYER_COUNT];
            int trickPlayers[PLAYER_COUNT];
            int ledSuit = -1;
            int position;

            sprintf(message, "\n--- Deal %d, Trick %d ---",
                    dealNumber, trick + 1);
            logAndPrint(logFile, message);

            for (position = 0; position < PLAYER_COUNT; position++) {
                int player = (leadPlayer + position) % PLAYER_COUNT;
                int cardIndex;
                Card playedCard;

                switch (player) {
                    case 0:
                        cardIndex = selectHumanCard(&players[player], ledSuit);
                        break;
                    case 2:
                        cardIndex = selectPartnerCard(
                            &players[player], ledSuit, trickCards, trickPlayers,
                            position, trumpSuit);
                        break;
                    default:
                        cardIndex = selectOpponentCard(
                            &players[player], ledSuit, trickCards, trickPlayers,
                            position, trumpSuit);
                        break;
                }

                if (cardIndex < 0 || cardIndex >= players[player].count) {
                    logAndPrint(logFile, "Match stopped: card selection failed.");
                    fclose(logFile);
                    return 1;
                }

                playedCard = players[player].cards[cardIndex];
                if (position == 0) {
                    ledSuit = playedCard.suit;
                }
                trickCards[position] = playedCard;
                trickPlayers[position] = player;

                sprintf(message, "%s played %s of %s.",
                        playerNames[player], rankNames[playedCard.rank],
                        suitNames[playedCard.suit]);
                logAndPrint(logFile, message);

                removeCard(&players[player], cardIndex);
                if (player == 2 &&
                    !removePartnerCardFromFile(playedCard)) {
                    logMessage(logFile,
                               "Warning: partner card file could not be updated.");
                }
            }

            leadPlayer = trickWinner(trickCards, trickPlayers,
                                     ledSuit, trumpSuit);
            if (leadPlayer == 0 || leadPlayer == 2) {
                team1Tricks++;
                logAndPrint(logFile, "Team 1 wins the trick.");
            } else {
                team2Tricks++;
                logAndPrint(logFile, "Team 2 wins the trick.");
            }
        }

        sprintf(message, "Deal result: Team 1 %d tricks; Team 2 %d tricks.",
                team1Tricks, team2Tricks);
        logAndPrint(logFile, message);

        if (scoreDeal(team1Tricks, team2Tricks, trumpTeam, specialDeal,
                      &team1Score, &team2Score)) {
            specialDeal = 1;
            logAndPrint(logFile,
                        "The deal is a draw. Next deal is a special 2-point deal.");
        } else {
            specialDeal = 0;
        }

        sprintf(message, "Score: Team 1 %d; Team 2 %d.",
                team1Score, team2Score);
        logAndPrint(logFile, message);
        printf("\n");

        trumpSelector = (trumpSelector + 1) % PLAYER_COUNT;
        dealNumber++;
    }

    if (team1Score >= 10) {
        logAndPrint(logFile, "Final result: Team 1 wins the match.");
    } else {
        logAndPrint(logFile, "Final result: Team 2 wins the match.");
    }
    sprintf(finalMessage, "Final score: Team 1 %d; Team 2 %d.",
            team1Score, team2Score);
    logAndPrint(logFile, finalMessage);

    fclose(logFile);
    return 0;
}
