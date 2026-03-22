// src/data/save_manager.c
#include "save_manager.h"
#include "file_manager.h"
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>
#include <stdio.h>
#include <string.h>

#define SAVE_DIR "saves/"

void createSaveDirectory(void) {
    struct stat st = {0};
    if (stat(SAVE_DIR, &st) == -1) {
        mkdir(SAVE_DIR, 0755);
    }
}

int listSaveFiles(char saves[][100]) {
    DIR *dir;
    struct dirent *ent;
    int count = 0;
    
    createSaveDirectory();
    
    dir = opendir(SAVE_DIR);
    if (!dir) return 0;
    
    while ((ent = readdir(dir)) != NULL && count < 20) {
        if (strstr(ent->d_name, ".sav")) {
            strcpy(saves[count], ent->d_name);
            count++;
        }
    }
    
    closedir(dir);
    return count;
}

bool quickSave(GameState* game, int slot) {
    createSaveDirectory();
    
    char filename[100];
    snprintf(filename, sizeof(filename), "%squicksave_%d.sav", SAVE_DIR, slot);
    
    return saveGameToFile(filename, game);
}

bool quickLoad(GameState* game, int slot) {
    char filename[100];
    snprintf(filename, sizeof(filename), "%squicksave_%d.sav", SAVE_DIR, slot);
    
    return loadGameFromFile(filename, game);
}

void deleteSave(const char* saveName) {
    char filename[100];
    snprintf(filename, sizeof(filename), "%s%s", SAVE_DIR, saveName);
    remove(filename);
}

void performAutosave(GameState* game) {
    createSaveDirectory();
    
    char filename[100];
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    
    snprintf(filename, sizeof(filename), "%sautosave_%04d%02d%02d_%02d%02d.sav",
             SAVE_DIR,
             tm->tm_year + 1900,
             tm->tm_mon + 1,
             tm->tm_mday,
             tm->tm_hour,
             tm->tm_min);
    
    saveGameToFile(filename, game);
}
