// src/core/player.h
#ifndef PLAYER_H
#define PLAYER_H

#include "tile.h"

#define MAX_HAND_SIZE 20
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    Tile hand[MAX_HAND_SIZE];
    int tileCount;
    int score;
    bool isAI;
} Player;

void initPlayer(Player *player, const char *name, int isAI);
void addTileToHand(Player *player, Tile tile);
void removeTileFromHand(Player *player, Tile tile);
void printPlayerHand(Player *player);
int calculateHandPoints(Player *player);
Tile getTileFromHand(Player *player, int index);
int findTileIndex(Player *player, Tile tile);
#endif
