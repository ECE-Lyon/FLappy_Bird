#ifndef MENU_H
#define MENU_H
#include "raylib.h"

typedef struct {
    int etat;          // 0 = accueil, 1 = compte, 2 = jeu, 3 = quitter, 4 = perdu
    float compte;
    int finalScore;
    int bestScore;
    int finalPieces;
   
} Menu;

Menu CreerMenu(void);
void MajMenu(Menu *menu);
void DessinerMenu(Menu menu, Font police, int larg, int haut, Texture2D texPiece, Rectangle srcPiece);
void ChargerScores(Menu *menu);
void SauverScores(Menu *menu, int score, int pieces);

#endif