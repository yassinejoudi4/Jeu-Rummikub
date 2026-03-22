// src/core/board.h
#ifndef BOARD_H
#define BOARD_H

#include "tile.h"

#define BOARD_SIZE 15

typedef struct {
    Tile tiles[BOARD_SIZE][BOARD_SIZE];
} Board;

void initBoard(Board *board);
void printBoard(Board *board);
Tile drawTile(Board *board);

#endif
