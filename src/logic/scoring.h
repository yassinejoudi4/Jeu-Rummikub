// src/logic/scoring.h
#ifndef SCORING_H
#define SCORING_H

#include "../core/player.h"

// Calcul des scores
int calculateRoundScore(Player players[], int playerCount, int winner);
void updatePlayerScores(Player players[], int playerCount, int roundScores[]);
int calculateFinalScore(Player *player, int roundsWon, int totalRounds);

#endif
