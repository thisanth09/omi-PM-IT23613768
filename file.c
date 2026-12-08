#include <stdio.h>

#include "file.h"

FILE *openGameLog(void) {
    FILE *logFile = fopen("game_log.txt", "a");

    if (logFile == NULL) {
        perror("Could not open game_log.txt");
    }
    return logFile;
}

void logMessage(FILE *logFile, const char *message) {  // Log a message to the game log file
    if (logFile != NULL) {
        fprintf(logFile, "%s\n", message);
        fflush(logFile);
    }
}

int writePartnerCards(const Player *partner) {  // Write the partner's cards to a file
    FILE *file = fopen("partner_cards.txt", "w");
    int i;

    if (file == NULL) {
        perror("Could not open partner_cards.txt");
        return 0;
    }

    fprintf(file, "%d\n", partner->count);
    for (i = 0; i < partner->count; i++) {
        fprintf(file, "%d %d\n",
                partner->cards[i].rank, partner->cards[i].suit);
    }

    if (fclose(file) != 0) {
        perror("Could not close partner_cards.txt");
        return 0;
    }
    return 1;
}

int removePartnerCardFromFile(Card card) {  // Remove a card from the partner's cards file after it has been played
    Card cards[HAND_SIZE];
    int count;
    int i;
    int cardIndex = -1;
    FILE *file = fopen("partner_cards.txt", "r");

    if (file == NULL) {
        perror("Could not read partner_cards.txt");
        return 0;
    }

    if (fscanf(file, "%d", &count) != 1 ||
        count < 0 || count > HAND_SIZE) {
        fprintf(stderr, "Invalid partner_cards.txt format.\n");
        fclose(file);
        return 0;
    }

    for (i = 0; i < count; i++) {
        if (fscanf(file, "%d %d", &cards[i].rank, &cards[i].suit) != 2 ||
            cards[i].rank < 0 || cards[i].rank >= RANK_COUNT ||
            cards[i].suit < 0 || cards[i].suit >= SUIT_COUNT) {
            fprintf(stderr, "Invalid card data in partner_cards.txt.\n");
            fclose(file);
            return 0;
        }
        if (cardIndex == -1 && cards[i].rank == card.rank &&
            cards[i].suit == card.suit) {
            cardIndex = i;
        }
    }

    if (fclose(file) != 0) {
        perror("Could not close partner_cards.txt after reading");
        return 0;
    }
    if (cardIndex == -1) {
        fprintf(stderr, "Played partner card was not found in partner_cards.txt.\n");
        return 0;
    }

    file = fopen("partner_cards.txt", "w");
    if (file == NULL) {
        perror("Could not update partner_cards.txt");
        return 0;
    }

    fprintf(file, "%d\n", count - 1);
    for (i = 0; i < count; i++) {
        if (i != cardIndex) {
            fprintf(file, "%d %d\n", cards[i].rank, cards[i].suit);
        }
    }

    if (fclose(file) != 0) {
        perror("Could not close partner_cards.txt after updating");
        return 0;
    }
    return 1;
}
