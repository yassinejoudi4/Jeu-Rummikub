// src/data/save_manager.h
#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include "../core/game.h"

// Gestionnaire de sauvegarde
void createSaveDirectory(void);
int listSaveFiles(char saves[][100]);
bool quickSave(GameState* game, int slot);
bool quickLoad(GameState* game, int slot);
void deleteSave(const char* saveName);
void performAutosave(GameState* game);

#endif
