// src/graphics/graphics.h
#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <raylib.h>
#include "../core/game.h"
#include "../ia/ai.h"

// Variables pour l'IA
extern bool gameWithAI;
extern AIBrain aiBrains[MAX_PLAYERS];

// Initialisation et fermeture
void initRaylibWindow(void);
void closeRaylibWindow(void);
void playGraphicalGame(void);

// Fonctions de dessin
void drawTileOnScreen(Tile tile, int x, int y, int width, int height, bool selected);
void drawPlayerHand(Player *player, int x, int y);
void drawBoard(Board *board, int x, int y);
Color getRaylibColorFromTileColor(TileColor tileColor);
void drawTextCentered(const char *text, int posX, int posY, int fontSize, Color color);
void drawGameScreen(GameState *game);
void drawAITurnMessage(const char* aiName, float thinkTime);
void drawDeckVisual(int tilesInDeck, int x, int y);

#endif
