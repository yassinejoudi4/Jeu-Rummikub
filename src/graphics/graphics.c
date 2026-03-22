// src/graphics/graphics.c - VERSION CORRIGÉE
#include "graphics.h"
#include "../core/game.h"
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>  // Ajouté pour rand()

// Variables globales
void drawDeckVisual(int tilesInDeck, int x, int y);
static int screenWidth = 1200;
static int screenHeight = 800;
bool gameWithAI = false;
AIBrain aiBrains[MAX_PLAYERS];
static int boardOffsetX = 0;
static int boardOffsetY = 0;

void initRaylibWindow(void) {
    InitWindow(screenWidth, screenHeight, "Rummikub - Version Graphique");
    SetTargetFPS(60);
}

void closeRaylibWindow(void) {
    CloseWindow();
}

Color getRaylibColorFromTileColor(TileColor tileColor) {
    switch(tileColor) {
        case TILE_RED:    return RED;
        case TILE_BLUE:   return BLUE;
        case TILE_YELLOW: return YELLOW;
        case TILE_BLACK:  return BLACK;
        case TILE_JOKER:  return MAGENTA;
        default:          return GRAY;
    }
}

void drawTileOnScreen(Tile tile, int x, int y, int width, int height, bool selected) {
    Color tileColor = getRaylibColorFromTileColor(tile.color);
    Color borderColor = selected ? GOLD : DARKGRAY;
    Color textColor = WHITE;
    
    // Ajuster la couleur du texte pour contraste
    if (tile.color == TILE_YELLOW || tile.color == TILE_JOKER) {
        textColor = BLACK;
    }
    
    DrawRectangleRounded((Rectangle){x, y, width, height}, 0.2f, 10, tileColor);
    DrawRectangleRoundedLines((Rectangle){x, y, width, height}, 0.2f, 10, borderColor);
    
    if (tile.isJoker) {
        DrawText("J", x + width/2 - 8, y + height/2 - 10, 24, textColor);
    } else if (tile.value > 0) {
        char valueText[10];
        snprintf(valueText, sizeof(valueText), "%d", tile.value);
        int textWidth = MeasureText(valueText, 24);
        DrawText(valueText, x + width/2 - textWidth/2, y + height/2 - 12, 24, textColor);
    }
}

void drawPlayerHand(Player *player, int x, int y) {
    int tileWidth = 60;  // Légèrement plus large
    int tileHeight = 80;
    int spacing = 5;
    int maxTilesInView = 15;  // Maximum de tuiles visibles sans défilement
    
    // Nom du joueur
    DrawText(player->name, x, y - 40, 24, WHITE);
    
    // Afficher les tuiles HORIZONTALEMENT
    int startX = x;
    for (int i = 0; i < player->tileCount && i < maxTilesInView; i++) {
        int tileX = startX + i * (tileWidth + spacing);
        int tileY = y;
        
        drawTileOnScreen(player->hand[i], tileX, tileY, tileWidth, tileHeight, false);
    }
    
    // Si plus de tuiles que l'affichage, indiquer
    if (player->tileCount > maxTilesInView) {
        char extra[50];
        snprintf(extra, sizeof(extra), "+%d autres", player->tileCount - maxTilesInView);
        DrawText(extra, startX + maxTilesInView * (tileWidth + spacing) + 10, y + 30, 18, LIGHTGRAY);
    }
    
    // Afficher le nombre de tuiles et score
    char info[100];
    snprintf(info, sizeof(info), "%d tuiles | Score: %d", player->tileCount, player->score);
    DrawText(info, x + 400, y - 40, 20, LIGHTGRAY);
}

void drawBoard(Board *board, int x, int y) {
    int visibleRows = 10;
    int visibleCols = 10;
    int tileWidth = 65;
    int tileHeight = 60;
    
    // Fond du plateau
    DrawRectangle(x - 5, y - 5, visibleCols * 70 + 10, visibleRows * 65 + 10, (Color){101, 67, 33, 255});
    
    // Dessiner les cases
    for (int i = 0; i < visibleRows; i++) {
        for (int j = 0; j < visibleCols; j++) {
            int actualRow = boardOffsetY + i;
            int actualCol = boardOffsetX + j;
            int tileX = x + j * 70;
            int tileY = y + i * 65;
            
            // Case vide avec couleur alternée
            Color cellColor = ((i + j) % 2 == 0) ? 
                (Color){140, 100, 60, 255} : 
                (Color){120, 80, 40, 255};
            
            DrawRectangle(tileX, tileY, tileWidth, tileHeight, cellColor);
            DrawRectangleLines(tileX, tileY, tileWidth, tileHeight, (Color){80, 50, 20, 255});
            
            // Afficher la tuile si présente
            if (actualRow < BOARD_SIZE && actualCol < BOARD_SIZE) {
                Tile tile = board->tiles[actualRow][actualCol];
                if (tile.value != 0 || tile.isJoker) {
                    drawTileOnScreen(tile, tileX + 5, tileY + 5, 55, 50, false);
                }
            }
            
            // Coordonnées (optionnel)
            if (visibleRows <= 10) { // Seulement si vue assez grande
                char coord[10];
                snprintf(coord, sizeof(coord), "%d,%d", actualRow, actualCol);
                DrawText(coord, tileX + 2, tileY + 2, 8, (Color){200, 200, 200, 100});
            }
        }
    }
    
    // Titre avec vue actuelle
    char title[100];
    snprintf(title, sizeof(title), "PLATEAU - Vue: (%d,%d) à (%d,%d)", 
             boardOffsetY, boardOffsetX, 
             boardOffsetY + visibleRows - 1, 
             boardOffsetX + visibleCols - 1);
    DrawText(title, x + visibleCols * 35 - MeasureText(title, 22)/2, y - 30, 22, WHITE);
}

void drawTextCentered(const char *text, int posX, int posY, int fontSize, Color color) {
    int textWidth = MeasureText(text, fontSize);
    DrawText(text, posX - textWidth/2, posY - fontSize/2, fontSize, color);
}

void drawAITurnMessage(const char* aiName, float thinkTime) {
    DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 150});
    
    char message[100];
    snprintf(message, sizeof(message), "%s réfléchit...", aiName);
    drawTextCentered(message, screenWidth/2, screenHeight/2 - 50, 40, YELLOW);
    
    int barWidth = 400;
    int barHeight = 20;
    int barX = screenWidth/2 - barWidth/2;
    int barY = screenHeight/2 + 20;
    
    DrawRectangle(barX, barY, barWidth, barHeight, GRAY);
    DrawRectangle(barX, barY, barWidth * thinkTime, barHeight, GREEN);
    DrawRectangleLines(barX, barY, barWidth, barHeight, WHITE);
    
    drawTextCentered("L'IA est en train de jouer...", screenWidth/2, screenHeight/2 + 60, 20, LIGHTGRAY);
}

void drawGameScreen(GameState *game) {
    ClearBackground((Color){30, 30, 60, 255});
    
    // En-tête
    DrawRectangle(0, 0, screenWidth, 80, (Color){20, 20, 40, 255});
    drawTextCentered("RUMMIKUB - PARTIE EN COURS", screenWidth/2, 40, 36, GOLD);
    
    // Infos jeu - CORRIGÉ
    Player* current = &game->players[game->currentPlayer];
    char info[100];
    
    // CORRECTION: Afficher le NOM du joueur
    snprintf(info, sizeof(info), "Joueur actuel: %s", current->name);
    DrawText(info, 20, 90, 24, WHITE);
    
    snprintf(info, sizeof(info), "Tuiles restantes dans la pioche: %d", game->tilesInDeck);
    DrawText(info, 20, 120, 20, LIGHTGRAY);
    
    snprintf(info, sizeof(info), "Tour: %d", game->currentPlayer + 1);
    DrawText(info, 20, 150, 20, LIGHTGRAY);
    
    // Plateau
    drawBoard(&game->board, 100, 200);
    
    // Main du joueur actuel
    if (!current->isAI) {
        drawPlayerHand(current, 100, 650);
    } else {
        // CORRECTION: Assurer que le nom est "IA" et non "IR"
        char aiName[50];
        if (strstr(current->name, "IR") || strstr(current->name, "Ir")) {
            strcpy(aiName, "IA");
        } else {
            strcpy(aiName, current->name);
        }
        
        DrawText(aiName, 100, 610, 24, WHITE);
        DrawText("(Main cachée - Intelligence Artificielle)", 100, 640, 18, LIGHTGRAY);
        
        char aiInfo[100];
        snprintf(aiInfo, sizeof(aiInfo), "Tuiles: %d | Score: %d", current->tileCount, current->score);
        DrawText(aiInfo, 100, 670, 20, LIGHTGRAY);
    }
    
    // Afficher la PIOCHE visuellement
    drawDeckVisual(game->tilesInDeck, screenWidth - 150, 100);
    
    // Instructions - CORRECTIONS DES FAUTES
    int instructionY = screenHeight - 60;
    if (!current->isAI) {
        // CORRECTIONS : "Piocher" au lieu de "Picher", "HOME" au lieu de "HOMI", "ECHAP" au lieu de "ECHAR"
        const char* instructions[] = {
            "ESPACE: Piocher une tuile",
            "CLIC GAUCHE: Sélectionner/Placer une tuile",
            "P: Passer son tour",
            "FLÈCHES: Déplacer la vue du plateau",
            "HOME: Réinitialiser la vue",
            "ECHAP: Quitter la partie"
        };
        
        for (int i = 0; i < 6; i++) {
            DrawText(instructions[i], 20, instructionY + i * 25, 18, LIGHTGRAY);
        }
    } else {
        DrawText("Tour de l'IA en cours...", 20, instructionY, 20, YELLOW);
        DrawText("Appuyez sur ECHAP pour quitter", 20, instructionY + 25, 18, LIGHTGRAY);
    }
    
    // Afficher les autres joueurs
    DrawText("--- AUTRES JOUEURS ---", screenWidth - 250, 90, 20, LIGHTGRAY);
    int yPos = 120;
    for (int i = 0; i < 2; i++) {  // Supposons 2 joueurs maximum
        if (i != game->currentPlayer) {
            char playerInfo[100];
            // CORRECTION: Remplacer "IR" par "IA" si nécessaire
            char displayName[50];
            if (strstr(game->players[i].name, "IR") && game->players[i].isAI) {
                strcpy(displayName, "IA");
            } else {
                strcpy(displayName, game->players[i].name);
            }
            
            snprintf(playerInfo, sizeof(playerInfo), "%s: %d tuiles | %d points", 
                    displayName, game->players[i].tileCount, game->players[i].score);
            DrawText(playerInfo, screenWidth - 250, yPos, 18, LIGHTGRAY);
            yPos += 30;
        }
    }
}

void drawConfigurationScreen(bool *configDone, bool *gameWithAI, AILevel *selectedLevel) {
    ClearBackground((Color){20, 20, 40, 255});
    
    drawTextCentered("CONFIGURATION", screenWidth/2, 80, 50, GOLD);
    drawTextCentered("RUMMIKUB", screenWidth/2, 140, 40, WHITE);
    
    Rectangle soloBtn = {screenWidth/2 - 200, 260, 400, 70};
    Rectangle aiBtn = {screenWidth/2 - 200, 350, 400, 70};
    
    Vector2 mousePos = GetMousePosition();
    
    // Bouton Mode Solo
    Color soloColor = CheckCollisionPointRec(mousePos, soloBtn) ? 
        (Color){60, 100, 150, 255} : (Color){40, 80, 120, 255};
    DrawRectangleRec(soloBtn, soloColor);
    DrawRectangleLinesEx(soloBtn, 3, WHITE);
    drawTextCentered("🎮 1. MODE SOLO", screenWidth/2, 295, 28, WHITE);
    drawTextCentered("(2 joueurs humains)", screenWidth/2, 325, 20, LIGHTGRAY);
    
    // Bouton Mode IA
    Color aiColor = CheckCollisionPointRec(mousePos, aiBtn) ? 
        (Color){60, 150, 100, 255} : (Color){40, 120, 80, 255};
    DrawRectangleRec(aiBtn, aiColor);
    DrawRectangleLinesEx(aiBtn, 3, WHITE);
    drawTextCentered("🤖 2. CONTRE IA", screenWidth/2, 385, 28, WHITE);
    drawTextCentered("(Affrontez l'IA)", screenWidth/2, 415, 20, LIGHTGRAY);
    
    // Sélection niveau IA
    bool showLevels = CheckCollisionPointRec(mousePos, aiBtn) || *gameWithAI;
    
    if (showLevels) {
        DrawRectangle(screenWidth/2 - 250, 450, 500, 180, (Color){30, 30, 60, 240});
        DrawRectangleLines(screenWidth/2 - 250, 450, 500, 180, GOLD);
        
        drawTextCentered("NIVEAU IA", screenWidth/2, 470, 26, YELLOW);
        
        Rectangle easyBtn = {screenWidth/2 - 220, 520, 140, 50};
        Rectangle mediumBtn = {screenWidth/2 - 60, 520, 140, 50};
        Rectangle hardBtn = {screenWidth/2 + 100, 520, 140, 50};
        
        // Bouton Facile
        Color easyColor = (*selectedLevel == AI_FACILE) ? GREEN : (Color){60, 100, 60, 255};
        DrawRectangleRec(easyBtn, easyColor);
        DrawRectangleLinesEx(easyBtn, 2, WHITE);
        drawTextCentered("FACILE", easyBtn.x + easyBtn.width/2, easyBtn.y + easyBtn.height/2 - 10, 22, WHITE);
        
        // Bouton Moyen
        Color mediumColor = (*selectedLevel == AI_MOYEN) ? ORANGE : (Color){100, 80, 40, 255};
        DrawRectangleRec(mediumBtn, mediumColor);
        DrawRectangleLinesEx(mediumBtn, 2, WHITE);
        drawTextCentered("MOYEN", mediumBtn.x + mediumBtn.width/2, mediumBtn.y + mediumBtn.height/2 - 10, 22, WHITE);
        
        // Bouton Difficile
        Color hardColor = (*selectedLevel == AI_DIFFICILE) ? RED : (Color){100, 40, 40, 255};
        DrawRectangleRec(hardBtn, hardColor);
        DrawRectangleLinesEx(hardBtn, 2, WHITE);
        drawTextCentered("DIFFICILE", hardBtn.x + hardBtn.width/2, hardBtn.y + hardBtn.height/2 - 10, 22, WHITE);
        
        // Gestion clics niveaux
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(mousePos, easyBtn)) *selectedLevel = AI_FACILE;
            if (CheckCollisionPointRec(mousePos, mediumBtn)) *selectedLevel = AI_MOYEN;
            if (CheckCollisionPointRec(mousePos, hardBtn)) *selectedLevel = AI_DIFFICILE;
        }
    }
    
    // Gestion clics modes
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(mousePos, soloBtn)) {
            *gameWithAI = false;
            *configDone = true;
        }
        if (CheckCollisionPointRec(mousePos, aiBtn)) {
            *gameWithAI = true;
            *configDone = true;
        }
    }
    
    // Touches clavier
    if (IsKeyPressed(KEY_ONE)) { *gameWithAI = false; *configDone = true; }
    if (IsKeyPressed(KEY_TWO)) { *gameWithAI = true; *configDone = true; }
    if (IsKeyPressed(KEY_F)) *selectedLevel = AI_FACILE;
    if (IsKeyPressed(KEY_M)) *selectedLevel = AI_MOYEN;
    if (IsKeyPressed(KEY_D)) *selectedLevel = AI_DIFFICILE;
    
    drawTextCentered("1=Solo  2=IA  F/M/D=Niveau  Clic=Sélection", 
                    screenWidth/2, screenHeight - 60, 20, LIGHTGRAY);
}

void playGraphicalGame(void) {
    initRaylibWindow();
    
    // Configuration
    bool configDone = false;
    AILevel selectedLevel = AI_MOYEN;
    
    // Écran de configuration
    while (!configDone && !WindowShouldClose()) {
        BeginDrawing();
        drawConfigurationScreen(&configDone, &gameWithAI, &selectedLevel);
        EndDrawing();
    }
    
    if (WindowShouldClose()) {
        closeRaylibWindow();
        return;
    }
    
    // Initialisation jeu
    const char* noms[2];
    int isAI[2];
    
    if (gameWithAI) {
        noms[0] = "Joueur";
        noms[1] = "IA";
        isAI[0] = 0;
        isAI[1] = 1;
        initAIBrain(&aiBrains[1], selectedLevel);
    } else {
        noms[0] = "Joueur 1";
        noms[1] = "Joueur 2";
        isAI[0] = 0;
        isAI[1] = 0;
    }
    
    GameState game;
    initGame(&game, 2, noms, isAI);
    
    // Variables jeu
    int selectedTile = -1;
    bool tileSelected = false;
    bool isAITurn = false;
    float aiThinkTimer = 0;
    bool aiHasPlayed = false;
    bool gameEnded = false;
    
    // Boucle principale
    while (!WindowShouldClose()) {
        // Vérifier fin de partie
        if (!gameEnded && (game.players[0].tileCount == 0 || game.players[1].tileCount == 0 || game.tilesInDeck == 0)) {
            gameEnded = true;
        }
        
        // Tour IA
        if (!gameEnded && gameWithAI && game.players[game.currentPlayer].isAI) {
            if (!isAITurn) {
                isAITurn = true;
                aiThinkTimer = 1.0f;  // Temps de réflexion réduit
                aiHasPlayed = false;
                printf("\n=== Tour de l'IA ===\n");
            } else if (aiThinkTimer > 0) {
                aiThinkTimer -= GetFrameTime();
            } else if (!aiHasPlayed) {
                Player* aiPlayer = &game.players[game.currentPlayer];
                makeAIMove(&aiBrains[game.currentPlayer], aiPlayer, &game.board, &game);
                aiHasPlayed = true;
                aiThinkTimer = 0.5f;  // Pause après le coup
            } else if (aiThinkTimer > 0) {
                aiThinkTimer -= GetFrameTime();
            } else {
                nextPlayer(&game);
                isAITurn = false;
                printf("=== Fin tour IA ===\n\n");
            }
        }
        
        // Tour joueur humain
        if (!gameEnded && !game.players[game.currentPlayer].isAI) {
            // Piocher
            if (IsKeyPressed(KEY_SPACE) && game.tilesInDeck > 0) {
                Tile newTile = drawTile(&game.board);
                addTileToHand(&game.players[game.currentPlayer], newTile);
                game.tilesInDeck--;
                printf("Tuile piochée: ");
                if (newTile.isJoker) printf("Joker\n");
                else printf("%d-%d\n", newTile.value, newTile.color);
                nextPlayer(&game);
            }
            
            // Passer son tour
            if (IsKeyPressed(KEY_P)) {
                printf("%s passe son tour\n", game.players[game.currentPlayer].name);
                nextPlayer(&game);
            }
            
            // Défilement plateau
            if (IsKeyPressed(KEY_UP) && boardOffsetY > 0) boardOffsetY--;
            if (IsKeyPressed(KEY_DOWN) && boardOffsetY < BOARD_SIZE - 10) boardOffsetY++;
            if (IsKeyPressed(KEY_LEFT) && boardOffsetX > 0) boardOffsetX--;
            if (IsKeyPressed(KEY_RIGHT) && boardOffsetX < BOARD_SIZE - 10) boardOffsetX++;
            if (IsKeyPressed(KEY_HOME)) { 
                boardOffsetX = 0; 
                boardOffsetY = 0; 
                printf("Vue plateau réinitialisée\n");
            }
            
            // Sélection tuile
            Vector2 mousePos = GetMousePosition();
            
            // Zone de sélection des tuiles (main du joueur)
            if (mousePos.y > 650 && mousePos.x > 100) {
                int tileWidth = 58;
                int tileIndex = (mousePos.x - 100) / tileWidth;
                
                if (tileIndex >= 0 && tileIndex < game.players[game.currentPlayer].tileCount) {
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        selectedTile = tileIndex;
                        tileSelected = true;
                        Tile selected = game.players[game.currentPlayer].hand[selectedTile];
                        printf("Tuile sélectionnée: ");
                        if (selected.isJoker) printf("Joker\n");
                        else printf("%d-%d\n", selected.value, selected.color);
                    }
                }
            }
            
            // Placement tuile
            if (tileSelected && IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
                // Zone du plateau
                if (mousePos.x >= 100 && mousePos.x <= 800 && 
                    mousePos.y >= 200 && mousePos.y <= 850) {
                    
                    int col = (mousePos.x - 100) / 70;
                    int row = (mousePos.y - 200) / 65;
                    int actualRow = boardOffsetY + row;
                    int actualCol = boardOffsetX + col;
                    
                    if (actualRow < BOARD_SIZE && actualCol < BOARD_SIZE) {
                        Tile tile = game.players[game.currentPlayer].hand[selectedTile];
                        game.board.tiles[actualRow][actualCol] = tile;
                        removeTileFromHand(&game.players[game.currentPlayer], tile);
                        
                        printf("Tuile placée en (%d,%d)\n", actualRow, actualCol);
                        nextPlayer(&game);
                    } else {
                        printf("Position invalide: (%d,%d)\n", actualRow, actualCol);
                    }
                }
                tileSelected = false;
                selectedTile = -1;
            }
        }
        
        // Dessin
        BeginDrawing();
        drawGameScreen(&game);
        
        // Afficher message tour IA
        if (gameWithAI && game.players[game.currentPlayer].isAI && isAITurn) {
            drawAITurnMessage(game.players[game.currentPlayer].name, 
                            (1.0f - aiThinkTimer) / 1.0f);
        }
        
        // Afficher tuile sélectionnée qui suit la souris
        if (tileSelected && selectedTile >= 0) {
            Vector2 mousePos = GetMousePosition();
            Tile tile = game.players[game.currentPlayer].hand[selectedTile];
            drawTileOnScreen(tile, mousePos.x - 27, mousePos.y - 37, 55, 75, true);
        }
        
        // Écran de fin de partie
        if (gameEnded) {
            DrawRectangle(0, 0, screenWidth, screenHeight, (Color){0, 0, 0, 200});
            
            // Déterminer le gagnant
            int winner = 0;
            int minTiles = game.players[0].tileCount;
            for (int i = 1; i < 2; i++) {
                if (game.players[i].tileCount < minTiles) {
                    minTiles = game.players[i].tileCount;
                    winner = i;
                }
            }
            
            char winMsg[100];
            snprintf(winMsg, sizeof(winMsg), "🎉 %s A GAGNÉ ! 🎉", game.players[winner].name);
            drawTextCentered(winMsg, screenWidth/2, screenHeight/2 - 50, 50, GOLD);
            
            // Afficher scores
            for (int i = 0; i < 2; i++) {
                char scoreMsg[100];
                snprintf(scoreMsg, sizeof(scoreMsg), "%s: %d points", 
                        game.players[i].name, game.players[i].score);
                drawTextCentered(scoreMsg, screenWidth/2, 
                               screenHeight/2 + 20 + i * 30, 24, 
                               i == winner ? YELLOW : WHITE);
            }
            
            drawTextCentered("Appuyez sur ECHAP pour quitter", 
                           screenWidth/2, screenHeight/2 + 100, 30, WHITE);
        }
        
        EndDrawing();
        
        if (IsKeyPressed(KEY_ESCAPE)) break;
    }
    
    closeRaylibWindow();
}
void drawDeckVisual(int tilesInDeck, int x, int y) {
    // Cadre de la pioche
    DrawRectangle(x - 10, y - 10, 120, 160, (Color){50, 50, 80, 255});
    DrawRectangleLines(x - 10, y - 10, 120, 160, GOLD);
    
    // Texte "PIOCHE"
    DrawText("PIOCHE", x + 20, y - 30, 22, YELLOW);
    
    // Représentation visuelle des tuiles empilées
    for (int i = 0; i < 5 && i < tilesInDeck / 5; i++) {
        int offset = i * 3;
        DrawRectangleRounded((Rectangle){x + offset, y + offset, 80, 100}, 0.2f, 10, 
                           (Color){200 - i*20, 50 + i*10, 50 + i*10, 255});
        DrawRectangleRoundedLines((Rectangle){x + offset, y + offset, 80, 100}, 0.2f, 10, WHITE);
    }
    
    // Nombre de tuiles
    char deckCount[50];
    snprintf(deckCount, sizeof(deckCount), "%d tuiles", tilesInDeck);
    DrawText(deckCount, x + 20, y + 120, 20, WHITE);
}
