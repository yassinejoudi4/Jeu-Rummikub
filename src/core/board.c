// src/core/board.c
#include "board.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void initBoard(Board *board) {
    // Initialiser toutes les cases à vides
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->tiles[i][j].value = 0;
            board->tiles[i][j].color = TILE_RED;
            board->tiles[i][j].isJoker = false;
        }
    }
}

void printBoard(Board *board) {
    printf("Plateau de jeu (%dx%d):\n", BOARD_SIZE, BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->tiles[i][j].value == 0) {
                printf(" . ");
            } else if (board->tiles[i][j].isJoker) {
                printf(" J ");
            } else {
                printf("%2d ", board->tiles[i][j].value);
            }
        }
        printf("\n");
    }
}

Tile drawTile(Board *board) {
    // Simuler le tirage d'une tuile aléatoire
    Tile tile;
    tile.value = (rand() % 13) + 1; // Valeurs 1-13
    tile.color = rand() % 4; // 0-3 pour les couleurs
    tile.isJoker = (rand() % 100) < 5; // 5% de chance d'être joker
    
    if (tile.isJoker) {
        tile.value = 0;
        tile.color = TILE_JOKER;
    }
    
    return tile;
}
