// src/core/game.h
#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "player.h"

#define MAX_PLAYERS 4

typedef struct {
    Player players[MAX_PLAYERS];
    int playerCount;
    int currentPlayer;
    Board board;
    int tilesInDeck;
} GameState;

void initGame(GameState *game, int playerCount, const char *names[], const int isAI[]);
void printGameState(GameState *game);
int isGameOver(GameState *game);
void nextPlayer(GameState *game);
void updateScores(Player players[], int count, int winner);

#endif
