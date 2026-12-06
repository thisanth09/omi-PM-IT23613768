#include <stdio.h>
#include <stdlib.h>

#include "computer.h"

static void clearInputLine(void) {
    int character;

    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

int selectTrumpSuit(void) {
    int choice;

    for (;;) {
        printf("\nChoose trump suit:\n");
        printf("1. Clubs\n2. Diamonds\n3. Hearts\n4. Spades\n");
        printf("Enter 1-4: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                return -1;
            }
            clearInputLine();
            printf("Please enter a number from 1 to 4.\n");
            continue;
        }
        if (choice >= 1 && choice <= SUIT_COUNT) {
            return choice - 1;
        }
        printf("Please enter a number from 1 to 4.\n");
    }
}

int selectHumanCard(const Player *player, int ledSuit) {
    int choice;
    int mustFollow = ledSuit != -1 && playerHasSuit(player, ledSuit);

    for (;;) {
        printf("\nYOUR TURN\n");
        displayHand(player);
        if (mustFollow) {
            printf("FOLLOW SUIT: You must play a %s card if possible.\n",
                   suitNames[ledSuit]);
        }
        printf("Choose a card number: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                return -1;
            }
            clearInputLine();
            printf("Please enter a valid card number.\n");
            continue;
        }
        if (choice < 1 || choice > player->count) {
            printf("That card number is not in your hand.\n");
            continue;
        }
        if (mustFollow && player->cards[choice - 1].suit != ledSuit) {
            printf("Invalid move: you must follow the suit led.\n");
            continue;
        }
        return choice - 1;
    }
}

static int cardBeats(Card candidate, Card current,
                     int ledSuit, int trumpSuit) {
    if (candidate.suit == trumpSuit && current.suit != trumpSuit) {
        return 1;
    }
    if (candidate.suit == current.suit &&
        candidate.rank > current.rank) {
        return 1;
    }
    if (candidate.suit == ledSuit &&
        current.suit != ledSuit &&
        current.suit != trumpSuit) {
        return 1;
    }
    return 0;
}

static int currentWinningIndex(const Card trickCards[], int trickCount,
                               int ledSuit, int trumpSuit) {
    int winner = 0;
    int i;

    for (i = 1; i < trickCount; i++) {
        if (cardBeats(trickCards[i], trickCards[winner],
                      ledSuit, trumpSuit)) {
            winner = i;
        }
    }
    return winner;
}

static int selectComputerCard(const Player *player, int ledSuit,
                              const Card trickCards[],
                              const int trickPlayers[], int trickCount,
                              int trumpSuit, int computerTeam,
                              int preserveWinningLead) {
    int valid[HAND_SIZE];
    int validCount = 0;
    int i;
    int teamCurrentlyWinning = 0;
    int bestWinningCard = -1;
    int bestWinningRank = RANK_COUNT + 1;

    if (player->count == 0) {
        return -1;
    }

    for (i = 0; i < player->count; i++) {
        if (ledSuit == -1 || !playerHasSuit(player, ledSuit) ||
            player->cards[i].suit == ledSuit) {
            valid[validCount++] = i;
        }
    }

    if (trickCount > 0) {
        int winnerIndex = currentWinningIndex(trickCards, trickCount,
                                              ledSuit, trumpSuit);
        int winningPlayer = trickPlayers[winnerIndex];
        int winningTeam = (winningPlayer == 0 || winningPlayer == 2) ? 1 : 2;
        teamCurrentlyWinning = (winningTeam == computerTeam);
    }

    /* Partner plays cheaply when its team has a chance to keep the trick.
       Otherwise it tries to overtake using the lowest winning card. */
    if (preserveWinningLead && trickCount > 0 && teamCurrentlyWinning) {
        for (i = 0; i < validCount; i++) {
            int index = valid[i];
            if (bestWinningCard == -1 ||
                player->cards[index].rank <
                    player->cards[bestWinningCard].rank) {
                bestWinningCard = index;
            }
        }
        if (bestWinningCard != -1) {
            return bestWinningCard;
        }
    }

    if (trickCount > 0) {
        int winnerIndex = currentWinningIndex(trickCards, trickCount,
                                              ledSuit, trumpSuit);
        for (i = 0; i < validCount; i++) {
            int index = valid[i];
            if (cardBeats(player->cards[index], trickCards[winnerIndex],
                          ledSuit, trumpSuit) &&
                player->cards[index].rank < bestWinningRank) {
                bestWinningRank = player->cards[index].rank;
                bestWinningCard = index;
            }
        }
        if (bestWinningCard != -1) {
            return bestWinningCard;
        }
    }

    bestWinningCard = valid[0];
    for (i = 1; i < validCount; i++) {
        int index = valid[i];
        if (player->cards[index].rank <
            player->cards[bestWinningCard].rank) {
            bestWinningCard = index;
        }
    }
    return bestWinningCard;
}

int selectPartnerCard(const Player *player, int ledSuit,
                      const Card trickCards[], const int trickPlayers[],
                      int trickCount, int trumpSuit) {
    return selectComputerCard(player, ledSuit, trickCards, trickPlayers,
                              trickCount, trumpSuit, 1, 1);
}

int selectOpponentCard(const Player *player, int ledSuit,
                       const Card trickCards[], const int trickPlayers[],
                       int trickCount, int trumpSuit) {
    return selectComputerCard(player, ledSuit, trickCards, trickPlayers,
                              trickCount, trumpSuit, 2, 0);
}
