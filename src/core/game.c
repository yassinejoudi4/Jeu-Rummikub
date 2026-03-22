// src/core/game.c
#include "game.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void initGame(GameState *game, int playerCount, const char *names[], const int isAI[]) {
    game->playerCount = playerCount;
    game->currentPlayer = 0;
    game->tilesInDeck = 106;
    
    srand(time(NULL));
    initBoard(&game->board);
    
    for (int i = 0; i < playerCount; i++) {
        initPlayer(&game->players[i], names[i], isAI[i]);
        
        // Donner 14 tuiles à chaque joueur
        for (int j = 0; j < 14; j++) {
            Tile tile = drawTile(&game->board);
            addTileToHand(&game->players[i], tile);
        }
    }
}

void printGameState(GameState *game) {
    printf("\n=== État du jeu ===\n");
    printf("Joueur actuel: %s\n", game->players[game->currentPlayer].name);
    printf("Tuiles restantes: %d\n", game->tilesInDeck);
    printf("\n");
    
    for (int i = 0; i < game->playerCount; i++) {
        printf("%s: %d tuiles, %d points\n", 
               game->players[i].name, 
               game->players[i].tileCount, 
               game->players[i].score);
    }
}

int isGameOver(GameState *game) {
    for (int i = 0; i < game->playerCount; i++) {
        if (game->players[i].tileCount == 0) {
            return 1;
        }
    }
    return game->tilesInDeck == 0;
}

void nextPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer + 1) % game->playerCount;
}

void updateScores(Player players[], int count, int winner) {
    int totalPoints = 0;
    
    for (int i = 0; i < count; i++) {
        if (i != winner) {
            totalPoints += calculateHandPoints(&players[i]);
        }
    }
    
    players[winner].score += totalPoints;
}
