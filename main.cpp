#include "raylib.h"
#include "Bazooka.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include "Ennemi.h"
#include "Grappin.h"
#include "FusilPrecision.h"
#include "Grenade.h"
#include "Mitraillette.h"
#include "Ver.h"
#include <algorithm>
#include <exception>
#include <vector>

int main() {
    constexpr int LARGEUR = 1280;
    constexpr int HAUTEUR = 720;
    constexpr int LARGEUR_CARTE = 2560;
    constexpr int HAUTEUR_CARTE = 1440;
    InitWindow(LARGEUR, HAUTEUR, "BEASTFRONT - Native C++");
    SetTargetFPS(60);

    try {
        CarteDestructible carte(LARGEUR_CARTE, HAUTEUR_CARTE);
        Ver joueur({180.0f, 180.0f});
        Ennemi ennemi({920.0f, 180.0f});
        Bazooka bazooka;
        Mitraillette mitraillette;
        FusilPrecision sniper;
        Grenade grenade;
        Grappin grappin;
        int armeSelectionnee = 0;
        Camera2D camera{};
        camera.offset = {LARGEUR * 0.5f, HAUTEUR * 0.5f};
        camera.target = joueur.GetPosition();
        camera.rotation = 0.0f;
        camera.zoom = 1.0f;

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            camera.target = joueur.GetPosition();
            camera.target.x = std::clamp(camera.target.x, LARGEUR * 0.5f,
                                         LARGEUR_CARTE - LARGEUR * 0.5f);
            camera.target.y = std::clamp(camera.target.y, HAUTEUR * 0.5f,
                                         HAUTEUR_CARTE - HAUTEUR * 0.5f);

            joueur.MettreAJour(dt, carte, camera);
            grappin.MettreAJour(dt, joueur, carte);
            ennemi.MettreAJour(dt, carte, joueur);

            if (IsKeyPressed(KEY_ONE)) armeSelectionnee = 0;
            if (IsKeyPressed(KEY_TWO)) armeSelectionnee = 1;
            if (IsKeyPressed(KEY_THREE)) armeSelectionnee = 2;
            if (IsKeyPressed(KEY_FOUR)) armeSelectionnee = 3;

            std::vector<Combattant*> combattants{&joueur, &ennemi};
            if (joueur.EstVivant() && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                if (armeSelectionnee == 0) bazooka.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());
                else if (armeSelectionnee == 1) mitraillette.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());
                else if (armeSelectionnee == 2) sniper.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());
                else grenade.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());
            }
            bazooka.MettreAJour(dt, carte, combattants);
            mitraillette.MettreAJour(dt, carte, {&ennemi});
            sniper.MettreAJour(dt, carte, {&ennemi});
            grenade.MettreAJour(dt, carte, combattants);

            BeginDrawing();
            ClearBackground(Color{18, 24, 38, 255});
            BeginMode2D(camera);
            carte.Dessiner();
            grappin.Dessiner(joueur.GetPosition());
            bazooka.Dessiner();
            mitraillette.Dessiner();
            sniper.Dessiner();
            grenade.Dessiner();
            ennemi.Dessiner();
            joueur.Dessiner();
            EndMode2D();

            DrawText("BEASTFRONT | NATIVE C++17", 20, 18, 24, RAYWHITE);
            DrawText("A/D ou fleches : deplacement", 20, 54, 17, LIGHTGRAY);
            DrawText("ESPACE : sauter", 20, 78, 17, LIGHTGRAY);
            DrawText("CLIC GAUCHE : tirer | CLIC DROIT : grappin", 20, 102, 17, LIGHTGRAY);
            DrawText("1 : bazooka | 2 : mitraillette | 3 : sniper | 4 : grenade", 20, 126, 17, LIGHTGRAY);
            const char* nomArme = armeSelectionnee == 0 ? "ARME : BAZOOKA" :
                                  armeSelectionnee == 1 ? "ARME : MITRAILLETTE" :
                                  armeSelectionnee == 2 ? "ARME : FUSIL DE PRECISION" : "ARME : GRENADE";
            DrawText(nomArme, 20, 150, 18, YELLOW);
            DrawText("ENNEMI : tirs automatiques | explosions : degats de zone", 20, 174, 17, LIGHTGRAY);
            if (!joueur.EstVivant()) DrawText("JOUEUR ELIMINE", 510, 70, 30, RED);
            if (!ennemi.EstVivant()) DrawText("ENNEMI ELIMINE", 510, 110, 26, LIME);
            DrawFPS(LARGEUR - 95, 18);
            EndDrawing();
        }
    } catch (const std::exception& erreur) {
        TraceLog(LOG_ERROR, "Erreur fatale : %s", erreur.what());
        CloseWindow();
        return 1;
    }
    CloseWindow();
    return 0;
}
