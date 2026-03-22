// src/ia/ai.h
#ifndef AI_H
#define AI_H

#include "../core/game.h"
#include "../core/player.h"
#include "../logic/rules.h"

// Niveaux de difficulté
typedef enum {
    AI_FACILE,
    AI_MOYEN,
    AI_DIFFICILE
} AILevel;

// Structure de l'IA
typedef struct {
    AILevel level;
    int thinkTime; // Temps de réflexion en ms
    int riskFactor; // 0-100, facteur de risque
} AIBrain;

// Initialisation
void initAIBrain(AIBrain *brain, AILevel level);

// Fonctions principales
Tile chooseTileToPlay(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game);
bool shouldDrawTile(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game);
void makeAIMove(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game);

// Fonctions d'évaluation
int evaluateHand(Player *player);
int evaluateBoardOpportunities(Board *board, Player *player);

// Stratégies
bool tryToCompleteSeries(Board *board, Player *player, Tile *playedTile);
bool tryToCompleteRun(Board *board, Player *player, Tile *playedTile);
bool tryToCreateNewGroup(Player *player, Tile *bestTile);

#endif
