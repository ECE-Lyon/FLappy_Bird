#include "raylib.h"
#include "bird.h"
#include "pipes.h"
#include "game.h"
#include "blocs.h"
#include "fleches.h"
#include "bonus.h"
#include "menu.h"
#include "end.h"
//-----------------------
#include <math.h>

//------------------------
#define NB_TUYAUX 4
#define ESPACE_TUYAUX 280   
//------------------------
#define NB_BLOCS 8
#define ESPACE_BLOCS 220
//------------------------
#define NB_FLECHES 7
//------------------------
#define NB_IMAGES_BIRD 4 
#define NB_IMAGES_PIECE 9 
#define ESPACE_PIECES 150
//#define NB_IMAGES_BURGER 17

//------------------------
#define NB_PIECES 12   
#define NB_VIES 3
#define PRIX_VIE 60 
#define NB_IMAGES_MORT 7
//------------------------
#define NB_OISEAUX 3


bool SurObstacle(Rectangle r, int niveau, Pipe tuyaux[], Bloc blocs[], int haut_ecran)
{
    if (niveau == 1) {
        for (int i = 0; i < NB_TUYAUX; i++) {
            // toute la colonne du tuyau, avec 30 pixels de marge de chaque côté
            Rectangle zone = { tuyaux[i].x - 30, 0, tuyaux[i].largTu + 60, haut_ecran };
            if (CheckCollisionRecs(r, zone)) return true;
        }
    }
    if (niveau == 2) {    
        for (int i = 0; i < NB_BLOCS; i++) {
            Rectangle zone = { blocs[i].rect.x - 30, blocs[i].rect.y - 30, blocs[i].rect.width + 60, blocs[i].rect.height + 60 };
            if (CheckCollisionRecs(r, zone)) return true;
        }
    }
    return false;
}
// gestion random
void EloignerDesObstacles(Bonus *b, int niveau, Pipe tuyaux[], Bloc blocs[], int larg_ecran, int haut_ecran)
{
    if (b->rect.x < larg_ecran) return;    // déjà visible : on ne le bouge plus
    for (int essai = 0; essai < 20; essai++) {
        if (!SurObstacle(b->rect, niveau, tuyaux, blocs, haut_ecran)) return;
        b->rect.x += 40;                   // on le pousse de 40 pixels
    }
}



int main(void)
{
    const int larg_ecran = 1000;
    const int haut_ecran = 800;
    float decorX = 0;
    float solX = 0;
    float cielX = 0;
    float zoomSol = 2;    
    float tempsAnim = 0;  
    float tempsAimant = 0;
    float tempsBouclier = 0;
    float tempsX2 = 0;
    float tempsBurger = 0;
    float tempsHurt = 0;
    float tempsMort = 0;  
    float tempsTremble = 0; 
    float yAvant = 0;   
    float penche = 0;   
    float tempsdu_Plus = 0;              
    Vector2 posidu_Plus = { 0, 0 };       // +1 apparaît 
    int imageBurger = 0;
    int imageActuelle = 0; 
    int nbPieces = 0;
    int imagePiece = 0;
    int vies = NB_VIES;
    int choixOiseau = 0;   // 0 = jaune, 1 = noir, 2 = pigeon

      

    InitWindow(larg_ecran, haut_ecran, "Flappy Bird");

    Texture2D texCiel = LoadTexture("assets/Sky_Islands/sky_G.png");
    SetTextureFilter(texCiel, TEXTURE_FILTER_POINT);
    //----------------------------------------------choix oiseau ----------------------
    // Texture2D texOiseau = LoadTexture("assets/Birds_Paid_Carysaurus/YellowBird/YellowBird-Fly.png");
    // SetTextureFilter(texOiseau, TEXTURE_FILTER_POINT);

    Texture2D oiseaux[NB_OISEAUX];
    oiseaux[0] = LoadTexture("assets/Birds_Paid_Carysaurus/YellowBird/YellowBird-Fly.png");
    oiseaux[1] = LoadTexture("assets/Birds_Paid_Carysaurus/Crow/Crow-Fly.png");
    oiseaux[2] = LoadTexture("assets/Birds_Paid_Carysaurus/Pigeon/Pigeon-Fly.png");
        for (int i = 0; i < NB_OISEAUX; i++) SetTextureFilter(oiseaux[i], TEXTURE_FILTER_POINT);
    //-------------------------------------------------------------------
    Texture2D texOiseau = LoadTexture("assets/Birds_Paid_Carysaurus/YellowBird/YellowBird-Fly.png");
    SetTextureFilter(texOiseau, TEXTURE_FILTER_POINT);

    Texture2D texSol = LoadTexture("assets/hurt_bird/tiles_meadow.png");
    SetTextureFilter(texSol, TEXTURE_FILTER_POINT);

    Texture2D texTuyau = LoadTexture("assets/hurt_bird/pipe.png");
    SetTextureFilter(texTuyau, TEXTURE_FILTER_POINT);

    Texture2D texFleche = LoadTexture("assets/hurt_bird/fleche-pixel-art.png");
    SetTextureFilter(texFleche, TEXTURE_FILTER_POINT);

    Texture2D texBloc = LoadTexture("assets/hurt_bird/blocs.png");
    SetTextureFilter(texBloc, TEXTURE_FILTER_POINT);

    Texture2D texPiece = LoadTexture("assets/bonus/coin2_20x20.png");
    SetTextureFilter(texPiece, TEXTURE_FILTER_POINT);

    Texture2D texCoeur = LoadTexture("assets/win_lost/heart_spritesheet_32x32.png");
    SetTextureFilter(texCoeur, TEXTURE_FILTER_POINT);

    Texture2D texOiseauMort = LoadTexture("assets/hurt_bird/YellowBird-Death.png");
    SetTextureFilter(texOiseauMort, TEXTURE_FILTER_POINT);

    
    SetTargetFPS(60);

    Font Police_Df = LoadFontEx("Police_Dafont/LSD.otf", 64, 0, 0);
    SetTextureFilter(Police_Df.texture, TEXTURE_FILTER_BILINEAR);

    Bird bird = CreerBird(200, haut_ecran / 2.0f);   
    Pipe tuyaux[NB_TUYAUX]; 
    for (int i = 0; i < NB_TUYAUX; i++){
        tuyaux[i] = CreerPipe(larg_ecran);
        tuyaux[i].x = larg_ecran + i * ESPACE_TUYAUX;   
    }

    Game game = CreerGame();  

    Bloc blocs[NB_BLOCS];
    for (int i = 0; i < NB_BLOCS; i++) {
        blocs[i] = CreerBloc(larg_ecran, haut_ecran);
        blocs[i].rect.x = larg_ecran + i * ESPACE_BLOCS;   //écart blocS
         
          if (i % 2 == 0) 
               blocs[i].rect.y = (haut_ecran - blocs[i].rect.height) / 2;       
    }

    Fleche fleches[NB_FLECHES];
    for (int i = 0; i < NB_FLECHES; i++) {
       fleches[i] = CreerFleche(i, NB_FLECHES, larg_ecran);
    }
   // fleches[i] = CreerFleche(i, NB_FLECHES, larg_ecran);
    
   //-------------------------------------------------------
    Bonus pieces[NB_PIECES];

    Bonus aimant = CreerBonus(larg_ecran, haut_ecran);
    aimant.rect.x += GetRandomValue(2500, 5500); // rare
    Texture2D texAimant = LoadTexture("assets/bonus/magnet.png");

    Bonus bouclier = CreerBonus(larg_ecran, haut_ecran);
    bouclier.rect.x += GetRandomValue(1500, 3000);
    Texture2D texBouclier = LoadTexture("assets/bonus/shield.png");

    Texture2D texBulle = LoadTexture("assets/bonus/bulle.png");
    SetTextureFilter(texBulle, TEXTURE_FILTER_POINT);

    Bonus Coinx2 = CreerBonus(larg_ecran, haut_ecran);
    Coinx2.rect.width = Coinx2.rect.height = 64;
    Coinx2.rect.x += GetRandomValue(1000, 2000);
    Texture2D texX2 = LoadTexture("assets/bonus/Coin_x2.png");

    Bonus burger = CreerBonus(larg_ecran, haut_ecran);
    burger.rect.width = burger.rect.height = 50;
    burger.rect.x += GetRandomValue(500, 2000);
    Texture2D texBurger = LoadTexture("assets/bonus/burger_spritesheet.png");

    for (int i = 0; i < NB_PIECES; i++) {
    pieces[i] = CreerBonus(larg_ecran, haut_ecran);
    pieces[i].rect.x = larg_ecran + i * ESPACE_PIECES;
    }

    Menu menu = CreerMenu();
    ChargerScores(&menu);

    // nbPieces = menu.finalPieces;
   while (!WindowShouldClose() && menu.etat != 3){ 
      
      MajMenu(&menu);

            if (tempsTremble > 0) tempsTremble -= GetFrameTime();

            if (menu.etat == 0) {
                if (IsKeyPressed(KEY_LEFT))  choixOiseau--;
                if (IsKeyPressed(KEY_RIGHT)) choixOiseau++;

                if (choixOiseau < 0) choixOiseau = NB_OISEAUX - 1;
                if (choixOiseau >= NB_OISEAUX) choixOiseau = 0;
            }
 

            if (menu.etat == 4) {
                tempsMort += GetFrameTime();

                int choix = 0;
                if (tempsMort > 0.8f) choix = ChoixFinPartie(nbPieces, PRIX_VIE);

                if (choix == 1) {               // ACHETER une vie
                    nbPieces -= PRIX_VIE;
                    vies = 1;
                    tempsHurt = 2;
                    menu.etat = 1;
                    menu.compte = 3;
                }


               if (choix == 2) {               

                   // SauverScores(&menu, (int)game.distance, nbPieces);

                   if (game.distance > 0) SauverScores(&menu, (int)game.distance, nbPieces);

                    bird = CreerBird(200, haut_ecran / 2.0f);
                    game = CreerGame();

                        for (int i = 0; i < NB_TUYAUX; i++) {
                            tuyaux[i] = CreerPipe(larg_ecran);
                            tuyaux[i].x = larg_ecran + i * ESPACE_TUYAUX;
                        }
                        for (int i = 0; i < NB_BLOCS; i++) {
                            blocs[i] = CreerBloc(larg_ecran, haut_ecran);
                            blocs[i].rect.x = larg_ecran + i * ESPACE_BLOCS;
                            if (i % 2 == 0) blocs[i].rect.y = (haut_ecran - blocs[i].rect.height) / 2;
                        }
                        for (int i = 0; i < NB_FLECHES; i++) {
                            fleches[i] = CreerFleche(i, NB_FLECHES, larg_ecran);
                        }
                    vies = NB_VIES;
                    nbPieces = menu.finalPieces;   
                    tempsHurt = 0;
                    tempsBouclier = 0;
                    tempsAimant = 0;
                    tempsBurger = 0;
                    tempsX2 = 0;

                    menu.etat = 0;              // retour au menu => dernier score
                }
            }

            tempsAnim += GetFrameTime();
                if (tempsAnim >= 0.08f) {
                    tempsAnim = 0;
                    imageActuelle = (imageActuelle + 1) % NB_IMAGES_BIRD;
                    imagePiece = (imagePiece + 1) % NB_IMAGES_PIECE;
                    imageBurger = (imageBurger + 1) % 6;
                }

        if (menu.etat == 2) {

            MajBird(&bird, larg_ecran, haut_ecran);   
            
            // limite sol
                float limiteSol = texSol.height * zoomSol;
                float ySolLimite = haut_ecran -  limiteSol;
                //------------------------------------
                // la moitié de la hauteur de l'oiseau 
                float demiOiseau = oiseaux[choixOiseau].height * 1.0f/ 2;
                //-------------------------------------

                if (bird.posi.y > ySolLimite - demiOiseau) {
                    bird.posi.y = ySolLimite - demiOiseau;

                    if (tempsBouclier <= 0 && tempsHurt <= 0) {
                        vies--;
                        tempsTremble = 0.3f;
                        tempsHurt = 1.5f;
                    }
                }
            

            MajGame(&game);
            // MajPipe(&tuyau, larg_ecran, haut_ecran);    

            // float vitesseSol = 60;
            float vitesseSol = tuyaux[0].vitesseD * 60;
            if (game.niveau == 2) vitesseSol = 200;
            if (game.niveau == 3) vitesseSol = 250;
            if (tempsBurger > 0) vitesseSol = vitesseSol * 2;
            solX -= vitesseSol * GetFrameTime();

            if (decorX <= -40) decorX += 40;   
            
            if (solX <= -texSol.width * zoomSol) solX += texSol.width * zoomSol;

            cielX -= 30.0f * GetFrameTime();
            if (cielX <= -larg_ecran) cielX += larg_ecran;

            // les deux parties du tuyau, sous forme de rectangles
            //---------------------------------------------------------------------------------------------------------------------------------

            if (game.niveau == 1) {
                for (int i = 0; i < NB_TUYAUX; i++){

                    MajPipe(&tuyaux[i], larg_ecran, haut_ecran);
                    if (tempsBurger > 0) MajPipe(&tuyaux[i], larg_ecran, haut_ecran);

                    Rectangle tuyauHaut = {
                        tuyaux[i].x,
                        0, tuyaux[i].largTu, 
                        tuyaux[i].HtrouY };     
                    Rectangle tuyauBas  = { 
                        tuyaux[i].x, 
                        tuyaux[i].HtrouY + tuyaux[i].trouHaut,                // clal fin de trou
                        tuyaux[i].largTu,
                        haut_ecran - tuyaux[i].HtrouY - tuyaux[i].trouHaut }; // clal hauteur tuyau bas


                        if (tempsBouclier <= 0 && tempsHurt <= 0 && (CheckCollisionCircleRec(bird.posi, bird.rayon, tuyauHaut) || CheckCollisionCircleRec(bird.posi, bird.rayon, tuyauBas))) {
                            
                            bird.posi.x = tuyaux[i].x - bird.rayon;
                            bird.cibleX = bird.posi.x;
                            vies--; 
                            tempsTremble = 0.3f;             
                            tempsHurt = 1.0f;  
                        }
                }

            }

            if (game.niveau == 2) {
                for (int i = 0; i < NB_BLOCS; i++) {

                    MajBloc(&blocs[i], larg_ecran, haut_ecran);
                    if (tempsBurger > 0) MajBloc(&blocs[i], larg_ecran, haut_ecran);
                    
                    // if (CheckCollisionCircleRec(bird.posi, bird.rayon, blocs[i].rect)) {
                    if (tempsBouclier <= 0 && tempsHurt <= 0 && CheckCollisionCircleRec(bird.posi, bird.rayon, blocs[i].rect)) {

                        bird.posi.x = blocs[i].rect.x - bird.rayon;
                        bird.cibleX = bird.posi.x;
                        vies--;
                        tempsTremble = 0.3f;
                        tempsHurt = 1.5f;
                    }
                }
            }

            if (game.niveau == 3) {
                for (int i = 0; i < NB_FLECHES; i++) {
                    MajFleche(&fleches[i], larg_ecran, haut_ecran);
                    if (tempsBurger > 0) MajFleche(&fleches[i], larg_ecran, haut_ecran);

                   // touché -> la flèche disparaît (-1 vie)
                   if (tempsBouclier <= 0 && tempsHurt <= 0 && CheckCollisionCircleRec(bird.posi, bird.rayon, RectFleche(fleches[i]))) {
                       
                       fleches[i] = CreerFleche(i, NB_FLECHES, larg_ecran);
                        vies--;
                        tempsTremble = 0.3f;
                        tempsHurt = 1.5f;
                    }
                }
            }
            //--------------------------------------------------------------------------------------------------------------------------------- 

           //tesanime

            aimant.rect.x -= vitesseSol * GetFrameTime();
                if (aimant.rect.x < -aimant.rect.width) {
                    aimant = CreerBonus(larg_ecran, haut_ecran);
                    aimant.rect.x += GetRandomValue(1500, 4000);
                }
                if (aimant.actif && CheckCollisionCircleRec(bird.posi, bird.rayon, aimant.rect)) {
                    aimant.actif = false;
                    tempsAimant = 6;
                }
                if (tempsAimant > 0) tempsAimant -= GetFrameTime();

            bouclier.rect.x -= vitesseSol * GetFrameTime();
                if (bouclier.rect.x < -bouclier.rect.width) {
                    bouclier = CreerBonus(larg_ecran, haut_ecran);
                    bouclier.rect.x += GetRandomValue(1500, 2000);
                }
                if (bouclier.actif && CheckCollisionCircleRec(bird.posi, bird.rayon, bouclier.rect)) {
                    bouclier.actif = false;
                    tempsBouclier = 5;
                }
                if (tempsBouclier > 0) tempsBouclier -= GetFrameTime();

            Coinx2.rect.x -= vitesseSol * GetFrameTime();
                if (Coinx2.rect.x < -Coinx2.rect.width) {
                    Coinx2 = CreerBonus(larg_ecran, haut_ecran);
                    Coinx2.rect.x += GetRandomValue(1000, 2000);
                    Coinx2.rect.width = Coinx2.rect.height = 64;
                }
                if (Coinx2.actif && CheckCollisionCircleRec(bird.posi, bird.rayon, Coinx2.rect)) {
                    Coinx2.actif = false;
                    nbPieces = nbPieces * 2;
                    tempsX2 = 7;
                }
                if (tempsX2 > 0) tempsX2 -= GetFrameTime();

            burger.rect.x -= vitesseSol * GetFrameTime();
                if (burger.rect.x < -burger.rect.width) {
                    burger = CreerBonus(larg_ecran, haut_ecran);
                    burger.rect.x += GetRandomValue(500, 2000);
                    burger.rect.width = burger.rect.height = 50;
                }
                if (burger.actif && CheckCollisionCircleRec(bird.posi, bird.rayon, burger.rect)) {
                    burger.actif = false;
                    tempsBurger = 5;
                    tempsBouclier = 5;   // traverse les obstacles
                }


                if (tempsBurger > 0) tempsBurger -= GetFrameTime();
                if (tempsHurt > 0) tempsHurt -= GetFrameTime();
              //  if (vies <= 0) menu.etat = 4;   // plus de vies 

                if (vies <= 0) {
                    menu.etat = 4;
                    tempsMort = 0;      // animation mort
                    tempsHurt = 0;
                }


                for (int i = 0; i < NB_PIECES; i++) {

                    if (pieces[i].rect.x < -pieces[i].rect.width) {
                        float x = pieces[i].rect.x + NB_PIECES * ESPACE_PIECES;
                        pieces[i] = CreerBonus(larg_ecran, haut_ecran);
                        pieces[i].rect.x = x;
                    }
                        MajBonus(&pieces[i], larg_ecran, haut_ecran, vitesseSol);

                            if (tempsAimant > 0) {
                                pieces[i].rect.x += (bird.posi.x - pieces[i].rect.x) * 0.1f;
                                pieces[i].rect.y += (bird.posi.y - pieces[i].rect.y) * 0.1f;
                            }

                            if (pieces[i].actif && CheckCollisionCircleRec(bird.posi, bird.rayon, pieces[i].rect)) {
                                pieces[i].actif = false;
                                nbPieces++;

                                tempsdu_Plus = 0.6f;                               // le +1 vit 0,6 seconde
                                posidu_Plus = (Vector2){ bird.posi.x, bird.posi.y - 40 };
                            }
                }


            EloignerDesObstacles(&aimant,   game.niveau, tuyaux, blocs, larg_ecran, haut_ecran);
            EloignerDesObstacles(&bouclier, game.niveau, tuyaux, blocs, larg_ecran, haut_ecran);
            EloignerDesObstacles(&Coinx2,   game.niveau, tuyaux, blocs, larg_ecran, haut_ecran);
            EloignerDesObstacles(&burger,   game.niveau, tuyaux, blocs, larg_ecran, haut_ecran);
                
            for (int i = 0; i < NB_PIECES; i++) {
             EloignerDesObstacles(&pieces[i], game.niveau, tuyaux, blocs, larg_ecran, haut_ecran);             
            }

        } 

        BeginDrawing();
        ClearBackground((Color){ 64, 224, 208, 255 });

        // Ecrant tremble
        Camera2D camera = { 0 };
        camera.zoom = 1.0f;
        if (tempsTremble > 0) {
            camera.offset.x = GetRandomValue(-8, 8);
            camera.offset.y = GetRandomValue(-8, 8);
        }
        BeginMode2D(camera);

        Rectangle srcCiel = { 0, 0, texCiel.width, texCiel.height };
        DrawTexturePro(texCiel, srcCiel, (Rectangle){ cielX, 0, larg_ecran, haut_ecran }, (Vector2){ 0, 0 }, 0, WHITE);
        DrawTexturePro(texCiel, srcCiel, (Rectangle){ cielX + larg_ecran, 0, larg_ecran, haut_ecran }, (Vector2){ 0, 0 }, 0, WHITE);


        float largSol = texSol.width * zoomSol;
        float hautSol = texSol.height * zoomSol;
        float ySol = haut_ecran - hautSol; //  bas de l'écran
        // x = 0
        for (float x = solX; x < larg_ecran; x += largSol) {
               DrawTextureEx(texSol, (Vector2){ x, ySol }, 0, zoomSol, WHITE);
        }

        //DessinerPipe(tuyau, haut_ecran);
        if (game.niveau == 1) {
            for (int i = 0; i < NB_TUYAUX; i++){ 
                DessinerPipe(tuyaux[i], haut_ecran, texTuyau);
            }
        }
        if (game.niveau == 2) {
            for (int i = 0; i < NB_BLOCS; i++) {

                Rectangle srcBloc = { 0, 0, texBloc.width, texBloc.height };
                DrawTexturePro(texBloc, srcBloc, blocs[i].rect, (Vector2){ 0, 0 }, 0, WHITE);
            }
        }
        if (game.niveau == 3) {
            for (int i = 0; i < NB_FLECHES; i++){ 

                Rectangle src = { 0, 0, texFleche.width, texFleche.height };
                DrawTexturePro(texFleche, src, RectFleche(fleches[i]), (Vector2){ 0, 0 }, 0, WHITE);
            }
        }

        // int largImage = texOiseau.width / NB_IMAGES_BIRD;
        // Rectangle source = { imageActuelle * largImage, 0, largImage, texOiseau.height };
        int largP = texPiece.width / NB_IMAGES_PIECE;
        int largB = texBurger.width / 6;
        int hautB = texBurger.height / 5;
        float flotte  = sinf(GetTime() * 4.0f) * 5.0f;
        float flotte2 = sinf(GetTime() * 4.0f + 1.5f) * 5.0f;
        float yOiseau = bird.posi.y;
        float Big_bird = 2.0f;
        int nbImages = NB_IMAGES_BIRD;
        int image = imageActuelle;

        if (menu.etat == 0 || menu.etat == 1) yOiseau += sinf(GetTime() * 3.0f) * 8.0f;   // flotte pendant le menu
        
        Texture2D texActuelle = oiseaux[choixOiseau];  // chaque image, on repart de l'oiseau normal

        if (menu.etat == 4) {
            texActuelle = texOiseauMort;
            nbImages = NB_IMAGES_MORT;
            image = (int)(tempsMort / 0.1f);
            if (image > NB_IMAGES_MORT - 1) image = NB_IMAGES_MORT - 1;
        }

        int largImage = texActuelle.width / nbImages;
        Rectangle source = { image * largImage, 0, largImage, texActuelle.height };
        Rectangle dest = { bird.posi.x, yOiseau, largImage * Big_bird, texActuelle.height * Big_bird };
        Vector2 centre = { dest.width / 2, dest.height / 2 };

        // l'oiseau penche (monte ou tombe)
        float cible = (bird.posi.y - yAvant) * 6.0f;
        if (cible > 60) cible = 60;      // nez pique
        if (cible < -30) cible = -30;    // tête lève 
        if (menu.etat != 2) cible = 0;  
        penche += (cible - penche) * 0.2f;   // tourne leger
        yAvant = bird.posi.y;
            
        if (tempsHurt <= 0 || (int)(tempsHurt * 4) % 2 == 0)
        DrawTexturePro(texActuelle, source, dest, centre, penche, WHITE);

        // les flèches < > à côté de l'oiseau (seulement dans le menu)
        if (menu.etat == 0) {
            DrawTextEx(Police_Df, "<", (Vector2){ bird.posi.x - 80, bird.posi.y - 15 }, 32, 2, WHITE);
            DrawTextEx(Police_Df, ">", (Vector2){ bird.posi.x + 60, bird.posi.y - 15 }, 32, 2, WHITE);
        }

          
        for (int i = 0; i < NB_PIECES; i++){
             if (pieces[i].actif)DrawTexturePro(texPiece, (Rectangle){ imagePiece * largP, 0, largP, texPiece.height }, pieces[i].rect, (Vector2){0,0}, 0, WHITE);
            } 

            DrawTexturePro(texPiece, (Rectangle){ imagePiece * largP, 0, largP, texPiece.height }, (Rectangle){ 20, 80, 24, 24 }, (Vector2){0,0}, 0, WHITE);
            DrawTextEx(Police_Df, TextFormat("x %d", nbPieces), (Vector2){ 50, 80 }, 24, 2, PINK);
           
               
                //---  flotte

                    // L'aimant animer
                    if (aimant.actif) {
                        Rectangle r = aimant.rect;
                        r.y += flotte2;
                        DrawTexturePro(texAimant, (Rectangle){0,0,texAimant.width,texAimant.height}, r, (Vector2){0,0}, 0, WHITE);
                    }

                    if (bouclier.actif) {
                        Rectangle r = bouclier.rect;
                        r.y += flotte;
                        DrawTexturePro(texBouclier, (Rectangle){0,0,texBouclier.width,texBouclier.height}, r, (Vector2){0,0}, 0, WHITE);
                    }
    //---
                    if ( Coinx2.actif) {
                        Rectangle r = Coinx2.rect;
                        r.y += flotte;
                        DrawTexturePro(texX2, (Rectangle){0,0,texX2.width,texX2.height}, r, (Vector2){0,0}, 0, WHITE);
                    }

                    // La bulle : elle clignote a 2 secondes restantes et puis disparaît
                    if (tempsBouclier > 0) {
                        if (tempsBouclier > 2 || (int)(tempsBouclier * 8) % 2 == 0) {
                            //DrawCircle(bird.posi.x, bird.posi.y, 35, Fade(SKYBLUE, 0.3f));  // boule transparente
                            //DrawCircleLines(bird.posi.x, bird.posi.y, 35, SKYBLUE);         // le bord

                            float tailleBulle = 80;   
                            Rectangle srcBulle  = { 0, 0, texBulle.width, texBulle.height };
                            Rectangle destBulle = { bird.posi.x - tailleBulle / 2, bird.posi.y - tailleBulle / 2, tailleBulle, tailleBulle };
                            DrawTexturePro(texBulle, srcBulle, destBulle, (Vector2){ 0, 0 }, 0, Fade(WHITE, 0.7f));
                        }
                    }

                    if (tempsX2 > 0) DrawTextEx(Police_Df, "Coins x2 !", (Vector2){ 430, 80 }, 44, 2, GOLD);
                    if (burger.actif) DrawTexturePro(texBurger, (Rectangle){ imageBurger * largB, hautB, largB, hautB }, burger.rect, (Vector2){0,0}, 0, WHITE);

                    // +1 et transparent
                    if (tempsdu_Plus > 0) {
                        tempsdu_Plus -= GetFrameTime();
                        float monte = (0.6f - tempsdu_Plus) * 60;      // monte petit 
                        DrawTextEx(Police_Df, "+1", (Vector2){ posidu_Plus.x, posidu_Plus.y - monte }, 32, 2, Fade(YELLOW, tempsdu_Plus / 0.6f));
                    }
            
                  EndMode2D();   // fin tremblement
                                 // flash rouge 
                    if (tempsTremble > 0) DrawRectangle(0, 0, 1000, 800, Fade(RED, tempsTremble));

                    for (int i = 0; i < NB_VIES; i++) {
                        Rectangle src = { 0, 0, 32, 32 };      // le coeur plein (1re image)
                        if (i >= vies) src.x = 128;            // le coeur vide (5e image)
                        Rectangle dest = { larg_ecran - 150 + i * 45, 15, 40, 40 };
                        DrawTexturePro(texCoeur, src, dest, (Vector2){0,0}, 0, WHITE);
                    }

            DrawTextEx(Police_Df, "Espace Game Bird", (Vector2){ 20, 20 }, 24, 2, PINK);
            DrawTextEx(Police_Df, TextFormat("%d m - Niveau %d", (int)game.distance, game.niveau), (Vector2){ 20, 50 }, 24, 2, PINK);
            DessinerMenu(menu, Police_Df, larg_ecran, haut_ecran, texPiece, (Rectangle){ 0, 0, largP, texPiece.height });
       
            if (menu.etat == 4 && tempsMort > 0.8f) DessinerFinPartie(Police_Df, (int)game.distance, nbPieces, PRIX_VIE);
     
        EndDrawing();
    }

   // SauverScores(&menu, (int)game.distance, nbPieces);
   if (game.distance > 0) SauverScores(&menu, (int)game.distance, nbPieces);

    UnloadTexture(texCiel);
   // UnloadTexture(texOiseau);
    for (int i = 0; i < NB_OISEAUX; i++) UnloadTexture(oiseaux[i]);
    UnloadTexture(texSol);
    UnloadTexture(texTuyau);
    UnloadTexture(texFleche);
    UnloadTexture(texBloc);
    UnloadTexture(texPiece);
    UnloadTexture(texAimant);
    UnloadTexture(texBouclier);
    UnloadTexture(texBulle);
    UnloadTexture(texX2);
    UnloadTexture(texBurger);
    UnloadTexture(texCoeur);
    UnloadTexture(texOiseauMort);
    UnloadFont(Police_Df);
    CloseWindow();
    return 0;
}