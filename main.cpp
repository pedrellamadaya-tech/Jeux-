#include "raylib.h"
#include "Bazooka.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include "Ennemi.h"
#include "Grappin.h"
#include "Ver.h"
#include <exception>
#include <vector>

int main() {
    constexpr int LARGEUR = 1280;
    constexpr int HAUTEUR = 720;
    InitWindow(LARGEUR, HAUTEUR, "BEASTFRONT - Native C++");
    SetTargetFPS(60);

    try {
        CarteDestructible carte(LARGEUR, HAUTEUR);
        Ver joueur({180.0f, 180.0f});
        Ennemi ennemi({920.0f, 180.0f});
        Bazooka bazooka;
        Grappin grappin;

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            grappin.MettreAJour(dt, joueur, carte);
            joueur.MettreAJour(dt, carte);
            ennemi.MettreAJour(dt, carte, joueur.GetPosition());

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && joueur.EstVivant())
                bazooka.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());

            std::vector<Combattant*> combattants{&joueur, &ennemi};
            bazooka.MettreAJour(dt, carte, combattants);

            BeginDrawing();
            ClearBackground(Color{18, 24, 38, 255});
            carte.Dessiner();
            grappin.Dessiner(joueur.GetPosition());
            bazooka.Dessiner();
            ennemi.Dessiner();
            joueur.Dessiner();
            DrawText("BEASTFRONT | NATIVE C++17", 20, 18, 24, RAYWHITE);
            DrawText("A/D ou fleches : deplacement", 20, 54, 17, LIGHTGRAY);
            DrawText("ESPACE : sauter", 20, 78, 17, LIGHTGRAY);
            DrawText("CLIC GAUCHE : bazooka | CLIC DROIT : grappin", 20, 102, 17, LIGHTGRAY);
            DrawText("VERT : joueur | ROUGE : ennemi | explosion : degats de zone", 20, 126, 17, LIGHTGRAY);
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