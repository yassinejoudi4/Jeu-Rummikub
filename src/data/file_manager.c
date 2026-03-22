// src/data/file_manager.c
#include "file_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool saveGameToFile(const char* filename, GameState* game) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Erreur: impossible de sauvegarder dans %s\n", filename);
        return false;
    }
    
    fprintf(file, "RUMMIKUB_SAVE\n");
    fprintf(file, "PLAYERS:%d\n", game->playerCount);
    fprintf(file, "CURRENT:%d\n", game->currentPlayer);
    fprintf(file, "TILES_LEFT:%d\n", game->tilesInDeck);
    
    for (int i = 0; i < game->playerCount; i++) {
        Player* p = &game->players[i];
        fprintf(file, "PLAYER:%s:%d:%d:%d\n", 
                p->name, p->score, p->tileCount, p->isAI);
        
        for (int j = 0; j < p->tileCount; j++) {
            Tile* t = &p->hand[j];
            fprintf(file, "TILE:%d:%d:%d\n", 
                    t->value, t->color, t->isJoker);
        }
    }
    
    fclose(file);
    printf("Partie sauvegardee dans %s\n", filename);
    return true;
}

bool loadGameFromFile(const char* filename, GameState* game) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Erreur: impossible de charger %s\n", filename);
        return false;
    }
    
    char line[256];
    int playerIndex = -1;
    int tileIndex = 0;
    
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = 0;
        
        if (strstr(line, "RUMMIKUB_SAVE")) {
            continue;
        }
        
        if (strstr(line, "PLAYERS:")) {
            sscanf(line, "PLAYERS:%d", &game->playerCount);
        }
        else if (strstr(line, "CURRENT:")) {
            sscanf(line, "CURRENT:%d", &game->currentPlayer);
        }
        else if (strstr(line, "TILES_LEFT:")) {
            sscanf(line, "TILES_LEFT:%d", &game->tilesInDeck);
        }
        else if (strstr(line, "PLAYER:")) {
            playerIndex++;
            tileIndex = 0;
            
            char name[50];
            int score, tileCount, isAI;
            sscanf(line, "PLAYER:%[^:]:%d:%d:%d", name, &score, &tileCount, &isAI);
            
            initPlayer(&game->players[playerIndex], name, isAI);
            game->players[playerIndex].score = score;
            game->players[playerIndex].tileCount = tileCount;
        }
        else if (strstr(line, "TILE:")) {
            if (playerIndex >= 0) {
                int value, color, isJoker;
                sscanf(line, "TILE:%d:%d:%d", &value, &color, &isJoker);
                
                Tile tile;
                tile.value = value;
                tile.color = color;
                tile.isJoker = isJoker;
                
                game->players[playerIndex].hand[tileIndex++] = tile;
            }
        }
    }
    
    fclose(file);
    printf("Partie chargee depuis %s\n", filename);
    return true;
}

void saveHighScores(const char* filename, Player* players, int count) {
    FILE* file = fopen(filename, "w");
    if (!file) return;
    
    fprintf(file, "MEILLEURS SCORES RUMMIKUB\n");
    fprintf(file, "=========================\n\n");
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d. %s: %d points\n", i+1, players[i].name, players[i].score);
    }
    
    fclose(file);
}

bool loadHighScores(const char* filename, Player* players, int maxCount) {
    FILE* file = fopen(filename, "r");
    if (!file) return false;
    
    char line[256];
    int count = 0;
    
    // Sauter l'en-tête
    for (int i = 0; i < 4; i++) {
        fgets(line, sizeof(line), file);
    }
    
    while (fgets(line, sizeof(line), file) && count < maxCount) {
        int rank, score;
        char name[50];
        
        if (sscanf(line, "%d. %[^:]: %d points", &rank, name, &score) == 3) {
            initPlayer(&players[count], name, 0);
            players[count].score = score;
            count++;
        }
    }
    
    fclose(file);
    return true;
}
