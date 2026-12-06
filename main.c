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

    logMessage(logFile, "=== Omi match started ===");
    printf("\n========================================\n");
    printf("             OMI CARD GAME\n");
    printf("          Team 1 vs Team 2\n");
    printf("========================================\n");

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

        sprintf(message, "===== Deal %d =====", dealNumber);
        logMessage(logFile, message);
        printf("\n\n==================== DEAL %d ====================\n",
               dealNumber);
        printf("CURRENT MATCH SCORE\n");
        printf("Team 1:- %d points\n", team1Score);
        printf("Team 2:- %d points\n", team2Score);
        if (specialDeal) {
            printf("*** SPECIAL DEAL: WINNER RECEIVES 2 POINTS ***\n");
            logMessage(logFile,
                       "Special deal: winning team receives 2 points.");
        }

        if (dealNumber == 1) {
            printf("Choose the trump suit for the first deal.\n");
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
        } else {
            trumpSuit = rand() % SUIT_COUNT;
        }

        trumpTeam = (trumpSelector == 0 || trumpSelector == 2) ? 1 : 2;
        leadPlayer = trumpSelector;

        sprintf(message, "Trump selector: %s; trump suit: %s.",
                playerNames[trumpSelector], suitNames[trumpSuit]);
        logMessage(logFile, message);
        printf("Trump selector: %s\n", playerNames[trumpSelector]);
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

            sprintf(message, "Deal %d, Trick %d",
                    dealNumber, trick + 1);
            logMessage(logFile, message);
            printf("\n----------------------------------------\n");
            printf("         DEAL %d - TRICK %d\n",
                   dealNumber, trick + 1);
            printf("----------------------------------------\n");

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

                sprintf(message, "CARD PLAYED: %s played %s of %s.",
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
                logAndPrint(logFile, "TEAM 1 WINS THE TRICK!");
            } else {
                team2Tricks++;
                logAndPrint(logFile, "TEAM 2 WINS THE TRICK!");
            }
            sprintf(message, "Trick %d completed.", trick + 1);
            logAndPrint(logFile, message);
        }

        printf("\n================ DEAL RESULTS ================\n");
        printf("Team 1:- %d tricks\n", team1Tricks);
        printf("Team 2:- %d tricks\n", team2Tricks);
        sprintf(message, "Deal result: Team 1:- %d tricks; Team 2:- %d tricks.",
                team1Tricks, team2Tricks);
        logMessage(logFile, message);

        if (scoreDeal(team1Tricks, team2Tricks, trumpTeam, specialDeal,
                      &team1Score, &team2Score)) {
            specialDeal = 1;
            printf("\nThe deal is a draw. No points are awarded.\n");
            printf("The next deal is a SPECIAL 2-POINT DEAL.\n");
            logMessage(logFile,
                       "The deal is a draw. Next deal is a special 2-point deal.");
        } else {
            int winningTeam = team1Tricks > team2Tricks ? 1 : 2;
            printf("\nTEAM %d WINS THE DEAL!\n", winningTeam);
            if (specialDeal) {
                printf("Team %d receives 2 points in the special deal.\n",
                       winningTeam);
                sprintf(message,
                        "Team %d receives 2 points in the special deal.",
                        winningTeam);
                logMessage(logFile, message);
            } else if (winningTeam == trumpTeam) {
                printf("Team %d receives 1 point because the "
                       "trump-selecting team won.\n", winningTeam);
                sprintf(message,
                        "Team %d receives 1 point because the "
                        "trump-selecting team won.",
                        winningTeam);
                logMessage(logFile, message);
            } else {
                printf("Team %d receives 2 points because the\n"
                       "trump-selecting team lost the deal.\n",
                       winningTeam);
                sprintf(message,
                        "Team %d receives 2 points because the "
                        "trump-selecting team lost the deal.",
                        winningTeam);
                logMessage(logFile, message);
            }
            specialDeal = 0;
        }

        printf("\n================= MATCH SCORE =================\n");
        printf("Team 1:- %d points\n", team1Score);
        printf("Team 2:- %d points\n", team2Score);
        sprintf(message, "Score: Team 1:- %d points; Team 2:- %d points.",
                team1Score, team2Score);
        logMessage(logFile, message);

        trumpSelector = (trumpSelector + 1) % PLAYER_COUNT;
        dealNumber++;
    }

    printf("\n================= MATCH OVER =================\n");
    if (team1Score >= 10) {
        logAndPrint(logFile, "TEAM 1 WINS THE MATCH!");
    } else {
        logAndPrint(logFile, "TEAM 2 WINS THE MATCH!");
    }
    sprintf(finalMessage, "Final score: Team 1:- %d points; Team 2:- %d points.",
            team1Score, team2Score);
    printf("%s\n", finalMessage);
    logMessage(logFile, finalMessage);

    fclose(logFile);
    return 0;
}
