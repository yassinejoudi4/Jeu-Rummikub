// main.c - Version finale complète
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <raylib.h>

#include "src/core/game.h"
#include "src/ia/ai.h"
#include "src/graphics/graphics.h"

// Fonction pour vider le buffer d'entrée
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Fonction pour lire un entier avec validation
int readInt(const char* prompt, int min, int max) {
    int value;
    char buffer[100];
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin)) {
            if (sscanf(buffer, "%d", &value) == 1) {
                if (value >= min && value <= max) {
                    return value;
                }
            }
        }
        printf("Veuillez entrer un nombre entre %d et %d\n", min, max);
    }
}

// Test des structures de base
void testStructures() {
    printf("\n=== Test des structures ===\n");
    
    Tile t1 = createTile(5, TILE_RED);
    printf("Tuile 1: ");
    printTile(t1);
    printf("\n");
    
    Tile joker = createJoker();
    printf("Joker: ");
    printTile(joker);
    printf("\n");
    
    Player p1;
    initPlayer(&p1, "Test", 0);
    addTileToHand(&p1, t1);
    addTileToHand(&p1, createTile(7, TILE_BLUE));
    addTileToHand(&p1, joker);
    
    printf("Main du joueur: ");
    printPlayerHand(&p1);
    printf("Points main: %d\n", calculateHandPoints(&p1));
}

// Fonction pour placer une tuile sur le plateau
void placeTileOnBoard(GameState *game, Tile tile, int row, int col) {
    if (row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE) {
        if (game->board.tiles[row][col].value == 0) { // Case vide
            game->board.tiles[row][col] = tile;
            printf("✓ Tuile placée en position (%d,%d)\n", row, col);
        } else {
            printf("✗ Cette case est déjà occupée!\n");
        }
    } else {
        printf("✗ Position invalide!\n");
    }
}

// Jeu interactif en console avec placement
void playInteractiveGame() {
    printf("\n=== JEU INTERACTIF ===\n");
    
    // Configuration simple
    const char* noms[] = {"Joueur 1", "Joueur 2"};
    int isAI[] = {0, 0};
    
    GameState game;
    initGame(&game, 2, noms, isAI);
    
    printf("Partie démarrée! Chaque joueur a 14 tuiles.\n");
    printf("Tuiles restantes dans le sac: %d\n\n", game.tilesInDeck);
    
    while (!isGameOver(&game)) {
        printf("\n═══════════════════════════════════════\n");
        printf("TOUR DE %s\n", game.players[game.currentPlayer].name);
        printf("═══════════════════════════════════════\n");
        
        printGameState(&game);
        
        Player* current = &game.players[game.currentPlayer];
        
        // Afficher la main
        printf("\nVotre main (%d tuiles):\n", current->tileCount);
        for (int i = 0; i < current->tileCount; i++) {
            printf("%d. ", i + 1);
            printTile(current->hand[i]);
            printf("\n");
        }
        printf("Points dans la main: %d\n", calculateHandPoints(current));
        
        // Menu d'actions
        printf("\n--- Actions disponibles ---\n");
        printf("1. Piocher une tuile\n");
        printf("2. Placer une tuile sur le plateau\n");
        printf("3. Voir le plateau\n");
        printf("4. Passer mon tour\n");
        printf("5. Quitter la partie\n");
        
        int choix = readInt("Votre choix (1-5): ", 1, 5);
        
        switch(choix) {
            case 1: // Piocher
                if (game.tilesInDeck > 0) {
                    Tile nouvelle = drawTile(&game.board);
                    addTileToHand(current, nouvelle);
                    game.tilesInDeck--;
                    printf("Vous avez pioché: ");
                    printTile(nouvelle);
                    printf("\n");
                    nextPlayer(&game);
                } else {
                    printf("Le sac est vide!\n");
                }
                break;
                
            case 2: // Placer une tuile
                if (current->tileCount > 0) {
                    int tuileIndex = readInt("Numéro de la tuile à placer (1 à N): ", 
                                           1, current->tileCount);
                    
                    Tile tuileAPlacer = current->hand[tuileIndex - 1];
                    printf("Vous avez sélectionné: ");
                    printTile(tuileAPlacer);
                    printf("\n");
                    
                    printf("Où placer la tuile? (plateau %dx%d)\n", BOARD_SIZE, BOARD_SIZE);
                    int ligne = readInt("Ligne (0 à 14): ", 0, BOARD_SIZE - 1);
                    int colonne = readInt("Colonne (0 à 14): ", 0, BOARD_SIZE - 1);
                    
                    // Placer la tuile
                    placeTileOnBoard(&game, tuileAPlacer, ligne, colonne);
                    
                    // Si placée avec succès, retirer de la main
                    if (game.board.tiles[ligne][colonne].value == tuileAPlacer.value) {
                        removeTileFromHand(current, tuileAPlacer);
                        printf("Tuile retirée de votre main.\n");
                        nextPlayer(&game);
                    }
                } else {
                    printf("Vous n'avez plus de tuiles à placer!\n");
                }
                break;
                
            case 3: // Voir le plateau
                printBoard(&game.board);
                continue; // Rester sur le même tour
                
            case 4: // Passer
                printf("Vous passez votre tour.\n");
                nextPlayer(&game);
                break;
                
            case 5: // Quitter
                printf("Partie abandonnée.\n");
                return;
        }
        
        // Vérifier si le joueur a gagné (main vide)
        if (current->tileCount == 0) {
            printf("\n🎉🎉🎉 FÉLICITATIONS ! %s a gagné ! 🎉🎉🎉\n", current->name);
            break;
        }
        
        // Pause pour lisibilité
        if (choix != 5) {
            printf("\nAppuyez sur Entrée pour continuer...");
            clearInputBuffer();
        }
    }
    
    // Fin de partie
    printf("\n═══════════════════════════════════════\n");
    printf("FIN DE PARTIE\n");
    printf("═══════════════════════════════════════\n");
    
    // Calcul des scores
    int gagnant = 0;
    int meilleurScore = calculateHandPoints(&game.players[0]);
    
    for (int i = 1; i < game.playerCount; i++) {
        int score = calculateHandPoints(&game.players[i]);
        if (score < meilleurScore) {
            meilleurScore = score;
            gagnant = i;
        }
    }
    
    printf("\n🏆 VAINQUEUR: %s ! 🏆\n", game.players[gagnant].name);
    
    // Mettre à jour les scores
    updateScores(game.players, game.playerCount, gagnant);
    
    printf("\nScores totaux:\n");
    for (int i = 0; i < game.playerCount; i++) {
        printf("%s: %d points\n", game.players[i].name, game.players[i].score);
    }
}

// Jeu simple (démo)
void playSimpleGame() {
    printf("\n=== JEU SIMPLE (Démo) ===\n");
    
    const char* noms[] = {"Alice", "Bob"};
    int isAI[] = {0, 0};
    
    GameState game;
    initGame(&game, 2, noms, isAI);
    
    printf("Démo: 3 tours avec pioche seulement\n");
    
    for (int tour = 1; tour <= 3; tour++) {
        printf("\n--- Tour %d ---\n", tour);
        
        for (int i = 0; i < game.playerCount; i++) {
            printf("\n%s joue...\n", game.players[i].name);
            
            if (game.tilesInDeck > 0) {
                Tile t = drawTile(&game.board);
                addTileToHand(&game.players[i], t);
                game.tilesInDeck--;
                printf("Pioche: ");
                printTile(t);
                printf("\n");
            }
            
            printf("Main actuelle: ");
            printPlayerHand(&game.players[i]);
        }
    }
    
    printf("\n=== Résultat ===\n");
    for (int i = 0; i < game.playerCount; i++) {
        printf("%s: %d points dans la main\n", 
               game.players[i].name, 
               calculateHandPoints(&game.players[i]));
    }
}

// Fonction principale
int main(int argc, char* argv[]) {
    // Initialisation aléatoire
    srand(time(NULL));
    
    // Mode graphique
    if (argc > 1 && strcmp(argv[1], "-gui") == 0) {
        printf("=== RUMMIKUB - Interface Graphique ===\n");
        printf("Lancement de l'interface Raylib...\n");
        playGraphicalGame();
        return 0;
    }
    
    // Mode console
    printf("═══════════════════════════════════════\n");
    printf("         RUMMIKUB - Console\n");
    printf("   Projet Algorithmique - ISTY\n");
    printf("═══════════════════════════════════════\n\n");
    
    printf("Lancez avec l'argument '-gui' pour l'interface graphique\n");
    printf("Exemple: ./bin/rummikub -gui\n\n");
    
    int choix;
    do {
        printf("=== MENU PRINCIPAL ===\n");
        printf("1. Tester les structures de base\n");
        printf("2. Jeu simple (démo)\n");
        printf("3. Jeu interactif complet\n");
        printf("4. Interface graphique (Raylib)\n");
        printf("5. Quitter\n");
        
        choix = readInt("Votre choix (1-5): ", 1, 5);
        
        switch(choix) {
            case 1:
                testStructures();
                break;
            case 2:
                playSimpleGame();
                break;
            case 3:
                playInteractiveGame();
                break;
            case 4:
                printf("\nLancement de l'interface graphique...\n");
                printf("Fermez la fenêtre pour revenir au menu.\n");
                playGraphicalGame();
                break;
            case 5:
                printf("Au revoir !\n");
                break;
        }
        
        if (choix != 5) {
            printf("\nAppuyez sur Entrée pour continuer...");
            clearInputBuffer();
        }
        
    } while (choix != 5);
    
    return 0;
}
