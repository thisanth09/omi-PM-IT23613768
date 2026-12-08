#include <stdio.h>
#include <stdlib.h>

#include "cards.h"

const char *rankNames[RANK_COUNT] = {
    "7", "8", "9", "10", "J", "Q", "K", "A"
};

const char *suitNames[SUIT_COUNT] = {
    "Clubs", "Diamonds", "Hearts", "Spades"
};

const char *playerNames[PLAYER_COUNT] = {
    "Player 1 (You)", "Player 2", "Player 3 (Partner)", "Player 4"
};

void initializeDeck(Card deck[]) {  //create cards
    int suit;
    int rank;
    int index = 0;

    for (suit = 0; suit < SUIT_COUNT; suit++) {
        for (rank = 0; rank < RANK_COUNT; rank++) {
            deck[index].rank = rank;
            deck[index].suit = suit;
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {  // change cards location
    int i;

    for (i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temporary = deck[i];
        deck[i] = deck[j];
        deck[j] = temporary;
    }
}

void dealCard(Card deck[], int *nextCard, Player *player) {   // give card to player
    if (*nextCard < DECK_SIZE && player->count < HAND_SIZE) {
        player->cards[player->count] = deck[*nextCard];
        player->count++;
        (*nextCard)++;
    }
}

void dealFirstFour(Card deck[], int *nextCard, Player players[]) { // give 4 cards to each player
    int player;
    int round;

    for (player = 0; player < PLAYER_COUNT; player++) {  // zero cards for each player
        players[player].count = 0;
    }

    for (round = 0; round < 4; round++) {     // 4 rounds of dealing
        for (player = 0; player < PLAYER_COUNT; player++) {   // each player gets a card
            dealCard(deck, nextCard, &players[player]);
        }
    }
}

void removeCard(Player *player, int index) {  // remove card from player hand
    int i;

    if (index < 0 || index >= player->count) {  //Checks the card position
        return;
    }

    for (i = index; i < player->count - 1; i++) { //Moves the remaining cards
        player->cards[i] = player->cards[i + 1];
    }
    player->count--;
}

int playerHasSuit(const Player *player, int suit) {  // Check if player has a card of the specified suit
    int i;

    for (i = 0; i < player->count; i++) {  // Check each card in the player's hand
        if (player->cards[i].suit == suit) {
            return 1;
        }
    }
    return 0;
}

void displayHand(const Player *player) {  // Display the player's hand
    int i;

    printf("\nYOUR CARDS\n");
    printf("-----------\n");
    for (i = 0; i < player->count; i++) {  // Display each card in the player's hand
        printf("%2d. %s of %s\n", i + 1,
               rankNames[player->cards[i].rank],
               suitNames[player->cards[i].suit]);
    }
}
