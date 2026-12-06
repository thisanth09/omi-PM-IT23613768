#include "game.h"

int trickWinner(const Card trickCards[], const int trickPlayers[],
                int ledSuit, int trumpSuit) {
    int i;
    int winningIndex = 0;

    for (i = 1; i < PLAYER_COUNT; i++) {
        const Card candidate = trickCards[i];
        const Card current = trickCards[winningIndex];
        int candidateWins = 0;

        if (candidate.suit == trumpSuit && current.suit != trumpSuit) {
            candidateWins = 1;
        } else if (candidate.suit == current.suit &&
                   candidate.rank > current.rank) {
            candidateWins = 1;
        } else if (candidate.suit == ledSuit &&
                   current.suit != ledSuit &&
                   current.suit != trumpSuit) {
            candidateWins = 1;
        }

        if (candidateWins) {
            winningIndex = i;
        }
    }
    return trickPlayers[winningIndex];
}

int scoreDeal(int team1Tricks, int team2Tricks, int trumpTeam,
              int specialDeal, int *team1Score, int *team2Score) {
    if (team1Tricks == team2Tricks) {
        return 1;
    }

    if (specialDeal) {
        if (team1Tricks > team2Tricks) {
            *team1Score += 2;
        } else {
            *team2Score += 2;
        }
    } else if (team1Tricks > team2Tricks) {
        if (trumpTeam == 1) {
            (*team1Score)++;
        } else {
            *team2Score += 2;
        }
    } else if (trumpTeam == 2) {
        (*team2Score)++;
    } else {
        *team1Score += 2;
    }

    return 0;
}
