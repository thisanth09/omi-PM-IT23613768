# OMI GAME (C)

## Project Files

- `main.c` – Controls the match and deals.
- `cards.h/c` – Defines cards and manages the deck and player hands.
- `game.h/c` – Determines trick winners and calculates scores.
- `computer.h/c` – Handles human input and computer player choices.
- `file.h/c` – Reads and updates the partner's hand and records game activity.
- `partner_cards.txt` – Stores a card count followed by rank/suit number pairs.
- `game_log.txt` – Records match activity and the final result.

## Build on Linux

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c cards.c game.c computer.c file.c -o omi_game
```

## Run

```bash
./omi_game
```

## Partner Card File Format

The first number represents the number of cards. Each following line contains rank and suit indexes.

- Ranks: 0–7 (7 through Ace).
- Suits: 0–3 (Clubs, Diamonds, Hearts, Spades).

The file is read and rewritten when Player 3 plays a card.

## Rules Implemented

- Four players participate in the game.
- Players 1 and 3 belong to Team 1.
- Players 2 and 4 belong to Team 2.
- Each player receives four cards before trump selection and the remaining four cards afterwards.
- The first trump selection is made by Player 1.
- Players must follow the suit led when they have that suit.
- The highest trump card wins the trick. If no trump is played, the highest card of the led suit wins.
- Each deal contains eight tricks.
- The team winning at least five tricks wins the deal.
- If the trump-selecting team wins, it receives one point.
- If the opposing team wins, it receives two points.
- A drawn deal (4–4) makes the following deal a special deal.
- The winner of a special deal receives two points.
- The match ends when a team reaches 10 points.

## Logging

The game records trump selection, card plays, trick winners, deal results, score updates and the final match result in `game_log.txt`.



##  Ubuntu terminal 
cd /mnt/d/y1/s1/pm/new/assessmant/Omi_Game

gcc main.c cards.c game.c computer.c file.c -o omi_game
./omi_game