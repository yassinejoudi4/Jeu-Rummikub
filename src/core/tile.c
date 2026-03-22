// src/core/tile.c
#include "tile.h"
#include <stdio.h>
#include <stdlib.h>

Tile createTile(int value, TileColor color) {
    Tile tile;
    tile.value = value;
    tile.color = color;
    tile.isJoker = false;
    return tile;
}

Tile createJoker(void) {
    Tile tile;
    tile.value = 0;
    tile.color = TILE_JOKER;
    tile.isJoker = true;
    return tile;
}

void printTile(Tile tile) {
    if (tile.isJoker) {
        printf("Joker");
    } else {
        const char* colorStr;
        switch(tile.color) {
            case TILE_RED: colorStr = "Rouge"; break;
            case TILE_BLUE: colorStr = "Bleu"; break;
            case TILE_YELLOW: colorStr = "Jaune"; break;
            case TILE_BLACK: colorStr = "Noir"; break;
            default: colorStr = "Inconnu";
        }
        printf("%d-%s", tile.value, colorStr);
    }
}

int compareTiles(const void* a, const void* b) {
    Tile* tileA = (Tile*)a;
    Tile* tileB = (Tile*)b;
    
    if (tileA->value != tileB->value) {
        return tileA->value - tileB->value;
    }
    return tileA->color - tileB->color;
}
