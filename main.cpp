#include "raylib.h"
#include "Bazooka.h"
#include "CarteDestructible.h"
#include "Ver.h"
#include <exception>

int main() {
    constexpr int LARGEUR = 1280;
    constexpr int HAUTEUR = 720;
    InitWindow(LARGEUR, HAUTEUR, "BEASTFRONT - Native C++");
    SetTargetFPS(60);

    try {
        CarteDestructible carte(LARGEUR, HAUTEUR);
        Ver joueur({180.0f, 180.0f});
        Bazooka bazooka;

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            joueur.MettreAJour(dt, carte);
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                bazooka.Tirer(joueur.GetPosition(), joueur.GetDirectionVisee());
            }
            bazooka.MettreAJour(dt, carte);

            BeginDrawing();
            ClearBackground(Color{18, 24, 38, 255});
            carte.Dessiner();
            bazooka.Dessiner();
            joueur.Dessiner();
            DrawText("BEASTFRONT | NATIVE C++17", 20, 18, 24, RAYWHITE);
            DrawText("A/D ou fleches : deplacement", 20, 54, 17, LIGHTGRAY);
            DrawText("ESPACE : sauter", 20, 78, 17, LIGHTGRAY);
            DrawText("CLIC GAUCHE : bazooka", 20, 102, 17, LIGHTGRAY);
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
