// src/logic/validation.h - VERSION CORRECTE
#ifndef VALIDATION_H
#define VALIDATION_H

#include "../core/tile.h"
#include "../core/board.h"

// Validation des coups
bool isValidMove(Board *board, Tile tiles[], int count, int row, int col);
bool canAddToCombination(Board *board, Tile tile, int comboRow, int comboCol);
bool canSplitCombination(Board *board, int comboRow, int comboCol, int splitPosition);
bool canTakeJoker(Board *board, Tile replacementTile, int jokerRow, int jokerCol);

#endif
