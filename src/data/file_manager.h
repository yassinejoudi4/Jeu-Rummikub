// src/data/file_manager.h
#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "../core/game.h"

// Gestion des fichiers
bool saveGameToFile(const char* filename, GameState* game);
bool loadGameFromFile(const char* filename, GameState* game);
void saveHighScores(const char* filename, Player* players, int count);
bool loadHighScores(const char* filename, Player* players, int maxCount);

#endif
