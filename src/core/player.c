// src/core/player.c
#include "player.h"
#include <stdio.h>
#include <string.h>

void initPlayer(Player *player, const char *name, int isAI) {
    strncpy(player->name, name, MAX_NAME_LENGTH - 1);
    player->name[MAX_NAME_LENGTH - 1] = '\0';
    player->tileCount = 0;
    player->score = 0;
    player->isAI = isAI;
}

void addTileToHand(Player *player, Tile tile) {
    if (player->tileCount < MAX_HAND_SIZE) {
        player->hand[player->tileCount] = tile;
        player->tileCount++;
    }
}

void removeTileFromHand(Player *player, Tile tile) {
    for (int i = 0; i < player->tileCount; i++) {
        if (player->hand[i].value == tile.value && 
            player->hand[i].color == tile.color &&
            player->hand[i].isJoker == tile.isJoker) {
            // Décaler les tuiles restantes
            for (int j = i; j < player->tileCount - 1; j++) {
                player->hand[j] = player->hand[j + 1];
            }
            player->tileCount--;
            break;
        }
    }
}

void printPlayerHand(Player *player) {
    printf("%s: ", player->name);
    for (int i = 0; i < player->tileCount; i++) {
        printTile(player->hand[i]);
        if (i < player->tileCount - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

int calculateHandPoints(Player *player) {
    int points = 0;
    for (int i = 0; i < player->tileCount; i++) {
        if (player->hand[i].isJoker) {
            points += 30; // Joker = 30 points
        } else {
            points += player->hand[i].value;
        }
    }
    return points;
}

// NOUVELLES FONCTIONS AJOUTÉES
Tile getTileFromHand(Player *player, int index) {
    if (index >= 0 && index < player->tileCount) {
        return player->hand[index];
    }
    Tile empty;
    empty.value = 0;
    empty.color = TILE_RED;
    empty.isJoker = false;
    return empty;
}

int findTileIndex(Player *player, Tile tile) {
    for (int i = 0; i < player->tileCount; i++) {
        if (player->hand[i].value == tile.value && 
            player->hand[i].color == tile.color &&
            player->hand[i].isJoker == tile.isJoker) {
            return i;
        }
    }
    return -1;
}

// Fonction pour échanger deux tuiles dans la main
void swapTilesInHand(Player *player, int index1, int index2) {
    if (index1 >= 0 && index1 < player->tileCount && 
        index2 >= 0 && index2 < player->tileCount) {
        Tile temp = player->hand[index1];
        player->hand[index1] = player->hand[index2];
        player->hand[index2] = temp;
    }
}

// Fonction pour trier la main par valeur puis couleur
void sortPlayerHand(Player *player) {
    // Tri à bulles simple
    for (int i = 0; i < player->tileCount - 1; i++) {
        for (int j = 0; j < player->tileCount - i - 1; j++) {
            if (player->hand[j].value > player->hand[j+1].value ||
                (player->hand[j].value == player->hand[j+1].value && 
                 player->hand[j].color > player->hand[j+1].color)) {
                swapTilesInHand(player, j, j+1);
            }
        }
    }
}

// Fonction pour vérifier si un joueur a une tuile spécifique
bool hasTile(Player *player, Tile tile) {
    return findTileIndex(player, tile) != -1;
}

// Fonction pour obtenir le nombre de jokers dans la main
int countJokersInHand(Player *player) {
    int count = 0;
    for (int i = 0; i < player->tileCount; i++) {
        if (player->hand[i].isJoker) {
            count++;
        }
    }
    return count;
}
