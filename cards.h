#ifndef CARDS_H
#define CARDS_H

#define SUIT_COUNT 4
#define RANK_COUNT 8
#define PLAYER_COUNT 4
#define HAND_SIZE 8
#define DECK_SIZE 32

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
    int count;
} Player;

extern const char *rankNames[RANK_COUNT];
extern const char *suitNames[SUIT_COUNT];
extern const char *playerNames[PLAYER_COUNT];

void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCard(Card deck[], int *nextCard, Player *player);
void dealFirstFour(Card deck[], int *nextCard, Player players[]);
void removeCard(Player *player, int index);
int playerHasSuit(const Player *player, int suit);
void displayHand(const Player *player);

#endif
