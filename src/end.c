#include "end.h"

static Rectangle panneauFin    = { 250, 250, 500, 300 };
static Rectangle boutonAcheter = { 280, 460, 200, 60 };
static Rectangle boutonArreter = { 520, 460, 200, 60 };

int ChoixFinPartie(int nbPieces, int prixVie)
{
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return 0;
    Vector2 souris = GetMousePosition();
    if (nbPieces >= prixVie && CheckCollisionPointRec(souris, boutonAcheter)) return 1;
    if (CheckCollisionPointRec(souris, boutonArreter)) return 2;
    return 0;
}

void DessinerFinPartie(Font police, int score, int nbPieces, int prixVie)
{
    Vector2 souris = GetMousePosition();
    bool surAcheter = CheckCollisionPointRec(souris, boutonAcheter);
    bool surArreter = CheckCollisionPointRec(souris, boutonArreter);

    DrawRectangleRounded(panneauFin, 0.2f, 10, Fade(BLACK, 0.75f));
    DrawRectangleLinesEx(panneauFin, 3, PINK);
    DrawTextEx(police, "Plus de vies !", (Vector2){ 280, 275 }, 40, 2, RED);
    DrawTextEx(police, TextFormat("Score : %d m", score), (Vector2){ 280, 335 }, 32, 2, WHITE);
    DrawTextEx(police, TextFormat("Pieces : %d", nbPieces), (Vector2){ 280, 385 }, 32, 2, YELLOW);

    // bouton acheter : vert si assez de pièces, gris sinon
    if (nbPieces >= prixVie) {
        DrawRectangleRounded(boutonAcheter, 0.3f, 10, surAcheter ? LIME : DARKGREEN);
        DrawTextEx(police, TextFormat("1 vie : %d", prixVie), (Vector2){ boutonAcheter.x + 25, boutonAcheter.y + 15 }, 28, 2, WHITE);
    } else {
        DrawRectangleRounded(boutonAcheter, 0.3f, 10, DARKGRAY);
        DrawTextEx(police, "Pas assez", (Vector2){ boutonAcheter.x + 25, boutonAcheter.y + 15 }, 28, 2, GRAY);
    }

    // bouton arrêter
    DrawRectangleRounded(boutonArreter, 0.3f, 10, surArreter ? RED : MAROON);
    DrawTextEx(police, "ARRETER", (Vector2){ boutonArreter.x + 30, boutonArreter.y + 15 }, 28, 2, WHITE);
}