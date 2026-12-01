#include "menu.h"
#include <stdio.h>

// Le petit panneau des boutons (l'écran fait 1000 x 800)
static Rectangle panneau     = { 300, 480, 400, 100 };
static Rectangle boutonStart = { 320, 500, 170, 60 };
static Rectangle boutonClose = { 510, 500, 170, 60 };

Menu CreerMenu(void)
{
    Menu menu;
    menu.etat = 0;
    menu.compte = 3;
    menu.finalScore = 0;
    menu.finalPieces = 0;
    menu.bestScore = 0;
    return menu;
}


void MajMenu(Menu *menu)
{
    if (menu->etat == 0) {
        Vector2 souris = GetMousePosition();
        bool clic = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // START : lance le chrono 3, 2, 1 (la touche Entrée marche aussi)
        if (IsKeyPressed(KEY_ENTER) || (clic && CheckCollisionPointRec(souris, boutonStart))) {
            menu->etat = 1;
            menu->compte = 3;
        }
        // CLOSE : on veut quitter
        if (clic && CheckCollisionPointRec(souris, boutonClose)) {
            menu->etat = 3;
        }
    }
    if (menu->etat == 1) {
        menu->compte -= GetFrameTime();
        if (menu->compte <= 0) menu->etat = 2;   // fini chrono
    }
}

void DessinerMenu(Menu menu, Font police, int larg, int haut, Texture2D texPiece, Rectangle srcPiece)
{
    
    if (menu.etat == 0) {
        //  scores
        DrawTextEx(police, TextFormat("Dernier score : %d m", menu.finalScore), (Vector2){ 330, 300 }, 32, 2, WHITE);
        DrawTextEx(police, TextFormat("Meilleur score : %d m", menu.bestScore), (Vector2){ 330, 350 }, 32, 2, GOLD);
        DrawTexturePro(texPiece, srcPiece, (Rectangle){ 330, 400, 32, 32 }, (Vector2){0,0}, 0, WHITE);
        DrawTextEx(police, TextFormat("Pieces : %d /60", menu.finalPieces), (Vector2){ 370, 400 }, 32, 2, YELLOW);

        //  panneau avec les 2 boutons
        Vector2 souris = GetMousePosition();
        bool surStart = CheckCollisionPointRec(souris, boutonStart);
        bool surClose = CheckCollisionPointRec(souris, boutonClose);

        DrawRectangleRounded(panneau, 0.3f, 10, Fade(BLACK, 0.7f));
        DrawRectangleLinesEx(panneau, 3, PINK);

        DrawRectangleRounded(boutonStart, 0.3f, 10, surStart ? LIME : DARKGREEN);
        DrawTextEx(police, "START", (Vector2){ boutonStart.x + 40, boutonStart.y + 15 }, 32, 2, WHITE);

        DrawRectangleRounded(boutonClose, 0.3f, 10, surClose ? RED : MAROON);
        DrawTextEx(police, "CLOSE", (Vector2){ boutonClose.x + 40, boutonClose.y + 15 }, 32, 2, WHITE);
    }
    
    // if (menu.etat == 2) return;
    // DrawRectangle(0, 0, larg, haut, (Color){0, 0, 0, 120});

    // if (menu.etat == 0) {
    //     DrawTextEx(police, TextFormat("Dernier score : %d m", menu.finalScore), (Vector2){ 330, 300 }, 32, 2, WHITE);
    //     DrawTextEx(police, TextFormat("Meilleur score : %d m", menu.bestScore), (Vector2){ 330, 350 }, 32, 2, GOLD);
    //     DrawTexturePro(texPiece, srcPiece, (Rectangle){ 330, 400, 32, 32 }, (Vector2){0,0}, 0, WHITE);
    //     DrawTextEx(police, TextFormat("Pièces : %d", menu.finalPieces), (Vector2){ 370, 400 }, 32, 2, YELLOW);
    //     DrawTextEx(police, "Appuie sur Entree", (Vector2){ 330, 450 }, 32, 2, PINK);

    // }
    if (menu.etat == 1)
    DrawTextEx(police, TextFormat("%d", (int)menu.compte + 1), (Vector2){ 480, 350 }, 96, 2, WHITE);
}

void ChargerScores(Menu *menu)
{
    FILE *fich = fopen("scores.txt", "r");
    if (fich != NULL) {
        fscanf(fich, "%d %d %d", &menu->finalScore, &menu->bestScore, &menu->finalPieces);
        fclose(fich);
    }
}

void SauverScores(Menu *menu, int score, int pieces)
{
    menu->finalScore = score;
    menu->finalPieces = pieces;
    if (score > menu->bestScore) menu->bestScore = score;

    FILE *fich = fopen("scores.txt", "w"); // ouvre eface et ecrie 
    if (fich != NULL) { 
        fprintf(fich, "%d %d %d", menu->finalScore, menu->bestScore, menu->finalPieces); // write 
        fclose(fich);
    }
}
