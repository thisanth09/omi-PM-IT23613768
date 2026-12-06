OMI GAME (C)

Files
  main.c       Controls the match and deals.
  cards.h/c    Defines cards and manages the deck and player hands.
  game.h/c     Determines trick winners and calculates scores.
  computer.h/c Handles human input and computer player choices.
  file.h/c     Reads and updates the partner's hand and records game activity.
  partner_cards.txt  Stores a card count followed by rank/suit number pairs.
  game_log.txt       Match activity and final result.

Build on Linux
  gcc -std=c11 -Wall -Wextra -pedantic main.c cards.c game.c computer.c file.c -o omi_game

Run
  ./omi_game

Partner card file format
  The first number is the number of cards. Each following line contains
  rank and suit indexes. Ranks are 0-7 (7 through Ace); suits are 0-3
  (Clubs, Diamonds, Hearts, Spades). The file is read and rewritten when
  Player 3 plays a card.

Rules implemented
  - Four players; Players 1 and 3 are Team 1.
  - Players 2 and 4 are Team 2.
  - The first four cards are dealt before trump is selected.
  - Players must follow the suit led when they have that suit.
  - The highest trump wins, otherwise the highest card of the led suit wins.
  - A deal has eight tricks. A team needs at least five tricks to win.
  - The trump-selecting team scores one point for a deal win.
    The other team scores two points if it wins.
  - A drawn deal makes the following deal a special deal worth two points.
  - The match ends when a team reaches 10 points.
