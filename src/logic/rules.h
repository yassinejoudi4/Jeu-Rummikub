#ifndef RULES_H
#define RULES_H

#include "../core/tile.h"
#include "../core/player.h"  // DÉPLACER ICI

typedef enum {
    COMBINATION_SERIES,
    COMBINATION_RUN,
    COMBINATION_INVALID
} CombinationType;

CombinationType validateCombination(Tile tiles[], int count);
bool isValidSeries(Tile tiles[], int count);
bool isValidRun(Tile tiles[], int count);
int calculateCombinationPoints(Tile tiles[], int count);
bool canPlayFirstTurn(Player *player, int minimumPoints);

#endif
