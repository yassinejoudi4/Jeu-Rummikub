// src/core/tile.h
#ifndef TILE_H
#define TILE_H

#include <stdbool.h>

typedef enum {
    TILE_RED,
    TILE_BLUE,
    TILE_YELLOW,
    TILE_BLACK,
    TILE_JOKER
} TileColor;

typedef struct {
    int value;
    TileColor color;
    bool isJoker;
} Tile;

Tile createTile(int value, TileColor color);
Tile createJoker(void);
void printTile(Tile tile);
int compareTiles(const void* a, const void* b);

#endif
