// src/logic/scoring.c
#include "scoring.h"

int calculateRoundScore(Player players[], int playerCount, int winner) {
    int totalPoints = 0;
    
    for (int i = 0; i < playerCount; i++) {
        if (i != winner) {
            totalPoints += calculateHandPoints(&players[i]);
        }
    }
    
    return totalPoints;
}

void updatePlayerScores(Player players[], int playerCount, int roundScores[]) {
    for (int i = 0; i < playerCount; i++) {
        players[i].score += roundScores[i];
    }
}

int calculateFinalScore(Player *player, int roundsWon, int totalRounds) {
    int baseScore = player->score;
    int bonus = roundsWon * 100; // Bonus pour les tours gagnés
    
    return baseScore + bonus;
}
