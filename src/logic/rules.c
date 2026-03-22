// src/logic/rules.c
#include "rules.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h> // Pour memcpy si nécessaire

CombinationType validateCombination(Tile tiles[], int count) {
    if (count < 3) return COMBINATION_INVALID;
    
    if (isValidSeries(tiles, count)) {
        return COMBINATION_SERIES;
    }
    
    if (isValidRun(tiles, count)) {
        return COMBINATION_RUN;
    }
    
    return COMBINATION_INVALID;
}

bool isValidSeries(Tile tiles[], int count) {
    if (count < 3 || count > 4) return false;
    
    int value = -1;
    // Trouver la valeur de référence (première tuile non-joker)
    for (int i = 0; i < count; i++) {
        if (!tiles[i].isJoker) {
            value = tiles[i].value;
            break;
        }
    }
    
    if (value == -1) {
        // Toutes sont des jokers - invalide pour une série
        return false;
    }
    
    bool colors[4] = {false}; // Supposons 4 couleurs
    
    for (int i = 0; i < count; i++) {
        if (tiles[i].isJoker) {
            // Joker accepté dans une série
            continue;
        }
        
        // Vérifier la valeur
        if (tiles[i].value != value) {
            return false;
        }
        
        // Vérifier la couleur unique
        if (colors[tiles[i].color]) {
            return false; // Couleur déjà utilisée
        }
        colors[tiles[i].color] = true;
    }
    
    return true;
}

bool isValidRun(Tile tiles[], int count) {
    if (count < 3) return false;
    
    // Séparer jokers et non-jokers
    Tile nonJokers[13];
    int nonJokerCount = 0;
    int jokerCount = 0;
    
    for (int i = 0; i < count; i++) {
        if (tiles[i].isJoker) {
            jokerCount++;
        } else {
            nonJokers[nonJokerCount++] = tiles[i];
        }
    }
    
    // S'il n'y a que des jokers, c'est invalide
    if (nonJokerCount == 0) return false;
    
    // Trier les non-jokers par valeur
    for (int i = 0; i < nonJokerCount - 1; i++) {
        for (int j = 0; j < nonJokerCount - i - 1; j++) {
            if (nonJokers[j].value > nonJokers[j+1].value) {
                Tile temp = nonJokers[j];
                nonJokers[j] = nonJokers[j+1];
                nonJokers[j+1] = temp;
            }
        }
    }
    
    // Vérifier que toutes les tuiles ont la même couleur
    TileColor color = nonJokers[0].color;
    for (int i = 1; i < nonJokerCount; i++) {
        if (nonJokers[i].color != color) {
            return false;
        }
    }
    
    // Vérifier la séquence avec utilisation des jokers
    int jokersAvailable = jokerCount;
    
    for (int i = 1; i < nonJokerCount; i++) {
        int gap = nonJokers[i].value - nonJokers[i-1].value - 1;
        
        if (gap < 0) {
            // Valeurs dupliquées
            return false;
        }
        
        if (gap > 0) {
            // Il y a un trou dans la séquence
            if (gap > jokersAvailable) {
                return false; // Pas assez de jokers
            }
            jokersAvailable -= gap;
        }
    }
    
    // Vérifier qu'on ne dépasse pas 13 (valeurs 1 à 13)
    int minValue = nonJokers[0].value - jokerCount;
    int maxValue = nonJokers[nonJokerCount-1].value + jokersAvailable;
    
    if (minValue < 1 || maxValue > 13) {
        return false;
    }
    
    return true;
}

int calculateCombinationPoints(Tile tiles[], int count) {
    int points = 0;
    
    for (int i = 0; i < count; i++) {
        if (tiles[i].isJoker) {
            points += 30; // Joker = 30 points
        } else {
            points += tiles[i].value;
        }
    }
    
    return points;
}

bool canPlayFirstTurn(Player *player, int minimumPoints) {
    // Pour vérifier si le joueur a une combinaison valide pour le premier tour
    Tile handCopy[14];
    int handCount = player->tileCount;
    
    // Copier la main
    for (int i = 0; i < handCount; i++) {
        handCopy[i] = player->hand[i];
    }
    
    // Essayer de trouver une combinaison valide
    // Note: Cette implémentation est basique - tu pourrais vouloir
    // implémenter un algorithme plus sophistiqué pour vérifier toutes
    // les combinaisons possibles dans la main
    
    // Version simplifiée pour démo
    int totalPoints = 0;
    for (int i = 0; i < handCount; i++) {
        if (player->hand[i].isJoker) {
            totalPoints += 30;
        } else {
            totalPoints += player->hand[i].value;
        }
    }
    
    // Vérifier s'il existe au moins une combinaison valide
    // Ceci est un placeholder - tu devrais implémenter une vraie vérification
    bool hasValidCombination = false;
    
    // Exemple de vérification simple (à améliorer)
    for (int i = 0; i <= handCount - 3; i++) {
        Tile testCombo[14];
        for (int j = 0; j < 3; j++) {
            testCombo[j] = player->hand[i + j];
        }
        
        if (validateCombination(testCombo, 3) != COMBINATION_INVALID) {
            hasValidCombination = true;
            break;
        }
    }
    
    return hasValidCombination && (totalPoints >= minimumPoints);
}
