#ifndef END_H
#define END_H
#include "raylib.h"

// Renvoie 1 = acheter une vie, 2 = arrêter, 0 = pas de clic
int ChoixFinPartie(int nbPieces, int prixVie);

// Dessine le panneau "Plus de vies !"
void DessinerFinPartie(Font police, int score, int nbPieces, int prixVie);

#endif