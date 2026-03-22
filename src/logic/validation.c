// src/logic/validation.c - VERSION SIMPLIFIÉE
#include "validation.h"
#include "rules.h"
#include <stdbool.h>

bool isValidMove(Board *board, Tile tiles[], int count, int row, int col) {
    // Version simplifiée pour compiler
    (void)board; (void)row; (void)col;
    
    // Juste valider la combinaison
    CombinationType type = validateCombination(tiles, count);
    return type != COMBINATION_INVALID;
}

bool canAddToCombination(Board *board, Tile tile, int comboRow, int comboCol) {
    (void)board; (void)tile; (void)comboRow; (void)comboCol;
    return true;  // Simplifié
}

bool canSplitCombination(Board *board, int comboRow, int comboCol, int splitPosition) {
    (void)board; (void)comboRow; (void)comboCol; (void)splitPosition;
    return true;  // Simplifié
}

bool canTakeJoker(Board *board, Tile replacementTile, int jokerRow, int jokerCol) {
    (void)board; (void)replacementTile; (void)jokerRow; (void)jokerCol;
    return true;  // Simplifié
}
