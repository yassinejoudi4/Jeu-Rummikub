// src/ia/ai.c - VERSION SIMPLIFIÉE SANS DÉFINITIONS DUPLIQUÉES
#include "ai.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

// DÉCLARATIONS AVANT UTILISATION
bool findCombinationInHand(Player *player, Tile *tile1, Tile *tile2, Tile *tile3);
bool canPlayWithBoard(Player *player, Board *board);
bool createCombinationOnBoard(AIBrain *brain, Player *aiPlayer, Board *board);
bool findCompleteCombination(Player *player, Tile combo[3]);

void initAIBrain(AIBrain *brain, AILevel level) {
    brain->level = level;
    
    switch(level) {
        case AI_FACILE:
            brain->thinkTime = 500;
            brain->riskFactor = 30;
            break;
        case AI_MOYEN:
            brain->thinkTime = 1000;
            brain->riskFactor = 50;
            break;
        case AI_DIFFICILE:
            brain->thinkTime = 2000;
            brain->riskFactor = 70;
            break;
    }
}

int evaluateHand(Player *player) {
    int score = 0;
    for (int i = 0; i < player->tileCount; i++) {
        if (player->hand[i].isJoker) {
            score += 30;
        } else {
            score += player->hand[i].value;
        }
    }
    return score;
}

bool shouldDrawTile(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game) {
    (void)game; // Supprime warning paramètre non utilisé
    
    // L'IA doit piocher seulement si elle ne peut pas jouer
    if (brain->level == AI_FACILE) {
        return (rand() % 100 < 40);
    }
    
    // Pour les niveaux supérieurs, vérifier d'abord si on peut jouer
    Tile t1, t2, t3;
    if (findCombinationInHand(aiPlayer, &t1, &t2, &t3)) {
        return false; // On a une combinaison, on joue
    }
    
    // Vérifier aussi les combinaisons possibles avec les tuiles du plateau
    if (brain->level == AI_DIFFICILE && canPlayWithBoard(aiPlayer, board)) {
        return false;
    }
    
    switch(brain->level) {
        case AI_MOYEN:
            return (rand() % 100 < 25);
        case AI_DIFFICILE:
            return (rand() % 100 < 15);
        default:
            return true;
    }
}

// Fonction améliorée pour trouver toutes les combinaisons possibles
bool findCombinationInHand(Player *player, Tile *tile1, Tile *tile2, Tile *tile3) {
    // Si moins de 3 tuiles, impossible
    if (player->tileCount < 3) return false;
    
    // Trier la main
    Tile sorted[20];
    memcpy(sorted, player->hand, player->tileCount * sizeof(Tile));
    
    // Tri par valeur puis couleur
    for (int i = 0; i < player->tileCount - 1; i++) {
        for (int j = 0; j < player->tileCount - i - 1; j++) {
            if (sorted[j].value > sorted[j+1].value ||
                (sorted[j].value == sorted[j+1].value && sorted[j].color > sorted[j+1].color)) {
                Tile temp = sorted[j];
                sorted[j] = sorted[j+1];
                sorted[j+1] = temp;
            }
        }
    }
    
    // Chercher série (même valeur, couleurs différentes)
    for (int i = 0; i < player->tileCount - 2; i++) {
        for (int j = i + 1; j < player->tileCount - 1; j++) {
            for (int k = j + 1; k < player->tileCount; k++) {
                if (sorted[i].value == sorted[j].value && 
                    sorted[i].value == sorted[k].value) {
                    
                    // Vérifier que les couleurs sont différentes
                    if (sorted[i].color != sorted[j].color &&
                        sorted[i].color != sorted[k].color &&
                        sorted[j].color != sorted[k].color) {
                        
                        *tile1 = sorted[i];
                        *tile2 = sorted[j];
                        *tile3 = sorted[k];
                        return true;
                    }
                }
            }
        }
    }
    
    // Chercher suite (même couleur, valeurs consécutives)
    for (int i = 0; i < player->tileCount - 2; i++) {
        for (int j = i + 1; j < player->tileCount - 1; j++) {
            for (int k = j + 1; k < player->tileCount; k++) {
                if (sorted[i].color == sorted[j].color &&
                    sorted[i].color == sorted[k].color) {
                    
                    // Trier les trois par valeur
                    Tile temp[3] = {sorted[i], sorted[j], sorted[k]};
                    for (int a = 0; a < 2; a++) {
                        for (int b = 0; b < 2 - a; b++) {
                            if (temp[b].value > temp[b+1].value) {
                                Tile swap = temp[b];
                                temp[b] = temp[b+1];
                                temp[b+1] = swap;
                            }
                        }
                    }
                    
                    // Vérifier si les valeurs sont consécutives
                    if (temp[0].value + 1 == temp[1].value &&
                        temp[1].value + 1 == temp[2].value) {
                        
                        *tile1 = temp[0];
                        *tile2 = temp[1];
                        *tile3 = temp[2];
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
}

// Nouvelle fonction pour trouver une combinaison COMPLÈTE (3 tuiles)
bool findCompleteCombination(Player *player, Tile combo[3]) {
    return findCombinationInHand(player, &combo[0], &combo[1], &combo[2]);
}

// Nouvelle fonction pour vérifier si on peut jouer avec le plateau existant
bool canPlayWithBoard(Player *player, Board *board) {
    // Cette fonction devrait vérifier si le joueur peut ajouter ses tuiles
    // aux combinaisons existantes sur le plateau
    // Pour simplifier, retournons false pour l'instant
    (void)player;
    (void)board;
    return false;
}

// Fonction locale simple pour valider une combinaison (sans conflit avec rules.h)
static bool isValidLocalCombination(Tile tiles[], int count) {
    if (count < 3) return false;
    
    // Vérification simple pour série
    bool isSeries = true;
    int value = -1;
    bool colors[4] = {false};
    
    for (int i = 0; i < count; i++) {
        if (tiles[i].isJoker) continue;
        
        if (value == -1) value = tiles[i].value;
        else if (tiles[i].value != value) isSeries = false;
        
        if (colors[tiles[i].color]) isSeries = false;
        colors[tiles[i].color] = true;
    }
    
    if (isSeries && value != -1) return true;
    
    // Vérification simple pour suite
    bool isRun = true;
    TileColor color = TILE_RED;
    int values[13];
    int validCount = 0;
    
    for (int i = 0; i < count; i++) {
        if (!tiles[i].isJoker) {
            if (validCount == 0) color = tiles[i].color;
            else if (tiles[i].color != color) isRun = false;
            values[validCount++] = tiles[i].value;
        }
    }
    
    if (validCount > 0 && isRun) {
        // Trier les valeurs
        for (int i = 0; i < validCount - 1; i++) {
            for (int j = 0; j < validCount - i - 1; j++) {
                if (values[j] > values[j+1]) {
                    int temp = values[j];
                    values[j] = values[j+1];
                    values[j+1] = temp;
                }
            }
        }
        
        // Vérifier consécutif
        for (int i = 1; i < validCount; i++) {
            if (values[i] != values[i-1] + 1) {
                isRun = false;
                break;
            }
        }
        
        if (isRun) return true;
    }
    
    return false;
}

// Nouvelle fonction pour créer une combinaison sur le plateau
bool createCombinationOnBoard(AIBrain *brain, Player *aiPlayer, Board *board) {
    (void)brain; // Supprime warning
    
    Tile combo[3];
    
    if (findCompleteCombination(aiPlayer, combo)) {
        // Valider la combinaison localement
        if (isValidLocalCombination(combo, 3)) {
            // Trouver une position pour placer la combinaison
            // Chercher 3 positions consécutives libres
            int positions[3][2];
            int found = 0;
            
            // Essayer de placer horizontalement
            for (int row = 0; row < BOARD_SIZE && found < 3; row++) {
                for (int col = 0; col < BOARD_SIZE - 2 && found < 3; col++) {
                    if (board->tiles[row][col].value == 0 &&
                        board->tiles[row][col+1].value == 0 &&
                        board->tiles[row][col+2].value == 0) {
                        
                        positions[0][0] = row; positions[0][1] = col;
                        positions[1][0] = row; positions[1][1] = col+1;
                        positions[2][0] = row; positions[2][1] = col+2;
                        found = 3;
                        break;
                    }
                }
            }
            
            if (found == 3) {
                // Placer les tuiles
                for (int i = 0; i < 3; i++) {
                    int row = positions[i][0];
                    int col = positions[i][1];
                    board->tiles[row][col] = combo[i];
                    removeTileFromHand(aiPlayer, combo[i]);
                }
                
                printf("✨ L'IA a créé une COMBINAISON de 3 tuiles!\n");
                
                // Afficher la combinaison
                printf("Combinaison: ");
                for (int i = 0; i < 3; i++) {
                    printTile(combo[i]);
                    if (i < 2) printf(" - ");
                }
                printf("\n");
                
                return true;
            }
        }
    }
    
    return false;
}

Tile chooseTileToPlay(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game) {
    (void)board; // Supprime warning
    (void)game;  // Supprime warning
    
    // D'abord essayer de créer une combinaison
    if (brain->level >= AI_MOYEN) {
        Tile combo[3];
        if (findCompleteCombination(aiPlayer, combo)) {
            return combo[0]; // Retourner la première tuile de la combinaison
        }
    }
    
    // STRATÉGIE FACILE : joue au hasard
    if (brain->level == AI_FACILE) {
        if (aiPlayer->tileCount > 0) {
            return aiPlayer->hand[rand() % aiPlayer->tileCount];
        }
    }
    
    // STRATÉGIE MOYENNE : essaie de se débarrasser des tuiles hautes
    if (brain->level == AI_MOYEN) {
        if (aiPlayer->tileCount > 0) {
            // Chercher la tuile de plus haute valeur
            int maxValue = 0;
            int maxIndex = 0;
            for (int i = 0; i < aiPlayer->tileCount; i++) {
                if (!aiPlayer->hand[i].isJoker && aiPlayer->hand[i].value > maxValue) {
                    maxValue = aiPlayer->hand[i].value;
                    maxIndex = i;
                }
            }
            return aiPlayer->hand[maxIndex];
        }
    }
    
    // STRATÉGIE DIFFICILE : stratégie avancée
    if (brain->level == AI_DIFFICILE) {
        // Priorité: Jokers (valent beaucoup de points)
        for (int i = 0; i < aiPlayer->tileCount; i++) {
            if (aiPlayer->hand[i].isJoker) {
                return aiPlayer->hand[i];
            }
        }
        
        // Chercher les tuiles qui ne font pas partie de combinaisons potentielles
        if (aiPlayer->tileCount > 0) {
            // Par défaut, première tuile
            return aiPlayer->hand[0];
        }
    }
    
    Tile empty = {0};
    return empty;
}

void makeAIMove(AIBrain *brain, Player *aiPlayer, Board *board, GameState *game) {
    printf("\n=== TOUR DE L'IA ===\n");
    printf("🤖 %s (IA niveau ", aiPlayer->name);
    
    switch(brain->level) {
        case AI_FACILE: printf("Facile"); break;
        case AI_MOYEN: printf("Moyen"); break;
        case AI_DIFFICILE: printf("Difficile"); break;
    }
    printf(")\n");
    
    // STRATÉGIE: D'abord essayer de créer une combinaison
    if (brain->level >= AI_MOYEN) {
        if (createCombinationOnBoard(brain, aiPlayer, board)) {
            printf("=== FIN TOUR IA (combinaison créée) ===\n\n");
            return; // L'IA a créé une combinaison, son tour est fini
        }
    }
    
    // Décision: piocher ou jouer
    if (shouldDrawTile(brain, aiPlayer, board, game) && game->tilesInDeck > 0) {
        // PIOCHE
        Tile newTile = drawTile(board);
        addTileToHand(aiPlayer, newTile);
        game->tilesInDeck--;
        printf("➤ L'IA a pioché: ");
        printTile(newTile);
        printf("\n");
    } else {
        // JOUER une seule tuile
        Tile tileToPlay = chooseTileToPlay(brain, aiPlayer, board, game);
        
        if (tileToPlay.value > 0 || tileToPlay.isJoker) {
            // Chercher une position libre
            bool placed = false;
            int row = 0, col = 0;
            
            for (row = 0; row < BOARD_SIZE && !placed; row++) {
                for (col = 0; col < BOARD_SIZE && !placed; col++) {
                    if (board->tiles[row][col].value == 0) {
                        placed = true;
                    }
                }
            }
            
            if (placed) {
                board->tiles[row][col] = tileToPlay;
                removeTileFromHand(aiPlayer, tileToPlay);
                
                printf("➤ L'IA a joué: ");
                printTile(tileToPlay);
                printf(" en (%d,%d)\n", row, col);
            } else {
                printf("✗ Pas de place libre sur le plateau\n");
            }
        } else {
            printf("➤ L'IA passe son tour (pas de tuile à jouer)\n");
        }
    }
    
    printf("=== FIN TOUR IA ===\n\n");
}
