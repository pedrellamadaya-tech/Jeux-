#include "raylib.h"
#include "Bazooka.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include "Ennemi.h"
#include "Grappin.h"
#include "FusilPrecision.h"
#include "Grenade.h"
#include "Mitraillette.h"
#include "SystemeParticules.h"
#include "Ver.h"
#include <algorithm>
#include <cmath>
#include <exception>
#include <memory>
#include <vector>

namespace {
constexpr int LARGEUR = 1280;
constexpr int HAUTEUR = 720;
constexpr int LARGEUR_CARTE = 2560;
constexpr int HAUTEUR_CARTE = 1440;

enum class EtatJeu { Menu, Partie, Pause, Victoire, Defaite };

bool Bouton(const char* texte, Rectangle zone, Vector2 souris, bool clique) {
    const bool survole = CheckCollisionPointRec(souris, zone);
    DrawRectangleRounded(zone, 0.22f, 8, survole ? Color{65, 125, 170, 255}
                                                  : Color{37, 67, 91, 255});
    DrawRectangleLinesEx(zone, 2.0f, Color{112, 183, 215, 255});
    const int taille = 25;
    DrawText(texte,
             static_cast<int>(zone.x + (zone.width - MeasureText(texte, taille)) * 0.5f),
             static_cast<int>(zone.y + (zone.height - taille) * 0.5f),
             taille, RAYWHITE);
    return survole && clique;
}

void DessinerFondMenu() {
    const float temps = static_cast<float>(GetTime());
    ClearBackground(Color{12, 20, 34, 255});
    for (int i = 0; i < 18; ++i) {
        const int x = (i * 173 + 40 + static_cast<int>(std::sin(temps * 0.35f + i) * 22.0f) + LARGEUR) % LARGEUR;
        const int y = (i * 97 + 30 + static_cast<int>(std::cos(temps * 0.25f + i * 0.7f) * 14.0f) + HAUTEUR) % HAUTEUR;
        const float pulsation = 0.65f + 0.35f * std::sin(temps * 2.0f + i);
        DrawCircle(x, y, (2.0f + static_cast<float>(i % 3)) * pulsation,
                   Color{66, 150, 190, 130});
    }
    DrawRectangleGradientV(0, 440, LARGEUR, 280,
                           Color{23, 45, 59, 0}, Color{23, 45, 59, 255});
    const float titrePulse = 1.0f + 0.025f * std::sin(temps * 2.0f);
    const int tailleTitre = static_cast<int>(76.0f * titrePulse);
    DrawText("BEASTFRONT", (LARGEUR - MeasureText("BEASTFRONT", tailleTitre)) / 2, 145, tailleTitre, RAYWHITE);
    DrawText("COMBAT. SURVIS. DOMINE.", (LARGEUR - MeasureText("COMBAT. SURVIS. DOMINE.", 27)) / 2, 235, 27, Color{112, 201, 224, 255});
}

struct Monde {
    std::unique_ptr<CarteDestructible> carte;
    std::unique_ptr<Ver> joueur;
    std::unique_ptr<Ennemi> ennemi;
    std::unique_ptr<Bazooka> bazooka;
    std::unique_ptr<Mitraillette> mitraillette;
    std::unique_ptr<FusilPrecision> sniper;
    std::unique_ptr<Grenade> grenade;
    std::unique_ptr<Grappin> grappin;
    int armeSelectionnee = 0;
    float vieJoueurPrecedente = 100.0f;
    float vieEnnemiPrecedente = 70.0f;
    float dureeSecousse = 0.0f;
    SystemeParticules particulesImpact;

    Monde()
        : carte(std::make_unique<CarteDestructible>(LARGEUR_CARTE, HAUTEUR_CARTE)),
          joueur(std::make_unique<Ver>(Vector2{180.0f, 180.0f})),
          ennemi(std::make_unique<Ennemi>(Vector2{920.0f, 180.0f})),
          bazooka(std::make_unique<Bazooka>()),
          mitraillette(std::make_unique<Mitraillette>()),
          sniper(std::make_unique<FusilPrecision>()),
          grenade(std::make_unique<Grenade>()),
          grappin(std::make_unique<Grappin>()) {}
};

void DessinerHUD(const Monde& monde) {
    DrawRectangle(12, 12, 570, 190, Color{10, 16, 27, 205});
    DrawText("BEASTFRONT | MATCH", 26, 22, 22, RAYWHITE);
    DrawText("A/D ou fleches : bouger   ESPACE : sauter", 26, 54, 16, LIGHTGRAY);
    DrawText("CLIC GAUCHE : tirer   CLIC DROIT : grappin", 26, 78, 16, LIGHTGRAY);
    DrawText("1 Bazooka | 2 Mitraillette | 3 Sniper | 4 Grenade", 26, 102, 16, LIGHTGRAY);
    const char* arme = monde.armeSelectionnee == 0 ? "BAZOOKA" :
                       monde.armeSelectionnee == 1 ? "MITRAILLETTE" :
                       monde.armeSelectionnee == 2 ? "FUSIL DE PRECISION" : "GRENADE";
    DrawText(TextFormat("ARME ACTIVE : %s", arme), 26, 132, 18, YELLOW);
    const float vieJoueur = std::clamp(monde.joueur->GetPointsDeVie() / 100.0f, 0.0f, 1.0f);
    const float vieEnnemi = std::clamp(monde.ennemi->GetPointsDeVie() / 70.0f, 0.0f, 1.0f);
    DrawText("JOUEUR", 26, 160, 14, LIME);
    DrawRectangle(92, 162, 170, 12, Color{35, 42, 48, 255});
    DrawRectangle(93, 163, static_cast<int>(168.0f * vieJoueur), 10,
                  vieJoueur > 0.5f ? Color{76, 210, 125, 255} : ORANGE);
    DrawText(TextFormat("%.0f PV", monde.joueur->GetPointsDeVie()), 270, 158, 16, RAYWHITE);
    DrawText("ENNEMI", 350, 160, 14, ORANGE);
    DrawRectangle(410, 162, 120, 12, Color{35, 42, 48, 255});
    DrawRectangle(411, 163, static_cast<int>(118.0f * vieEnnemi), 10, Color{225, 75, 82, 255});
    DrawText(TextFormat("%.0f PV", monde.ennemi->GetPointsDeVie()), 535, 158, 16, RAYWHITE);
    DrawText("ECHAP : pause", LARGEUR - 170, 20, 17, RAYWHITE);
}

void MettreAJourPartie(Monde& monde, float dt, Camera2D& camera) {
    camera.target = monde.joueur->GetPosition();
    camera.target.x = std::clamp(camera.target.x, LARGEUR * 0.5f,
                                 LARGEUR_CARTE - LARGEUR * 0.5f);
    camera.target.y = std::clamp(camera.target.y, HAUTEUR * 0.5f,
                                 HAUTEUR_CARTE - HAUTEUR * 0.5f);

    monde.joueur->MettreAJour(dt, *monde.carte, camera);
    monde.grappin->MettreAJour(dt, *monde.joueur, *monde.carte);
    monde.ennemi->MettreAJour(dt, *monde.carte, *monde.joueur);

    if (IsKeyPressed(KEY_ONE)) monde.armeSelectionnee = 0;
    if (IsKeyPressed(KEY_TWO)) monde.armeSelectionnee = 1;
    if (IsKeyPressed(KEY_THREE)) monde.armeSelectionnee = 2;
    if (IsKeyPressed(KEY_FOUR)) monde.armeSelectionnee = 3;

    std::vector<Combattant*> combattants{monde.joueur.get(), monde.ennemi.get()};
    if (monde.joueur->EstVivant() && IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        if (monde.armeSelectionnee == 0)
            monde.bazooka->Tirer(monde.joueur->GetPosition(), monde.joueur->GetDirectionVisee());
        else if (monde.armeSelectionnee == 1)
            monde.mitraillette->Tirer(monde.joueur->GetPosition(), monde.joueur->GetDirectionVisee());
        else if (monde.armeSelectionnee == 2)
            monde.sniper->Tirer(monde.joueur->GetPosition(), monde.joueur->GetDirectionVisee());
        else
            monde.grenade->Tirer(monde.joueur->GetPosition(), monde.joueur->GetDirectionVisee());
    }

    monde.bazooka->MettreAJour(dt, *monde.carte, combattants);
    monde.mitraillette->MettreAJour(dt, *monde.carte, {monde.ennemi.get()});
    monde.sniper->MettreAJour(dt, *monde.carte, {monde.ennemi.get()});
    monde.grenade->MettreAJour(dt, *monde.carte, combattants);

    monde.particulesImpact.MettreAJour(dt);
    const float vieJoueur = monde.joueur->GetPointsDeVie();
    const float vieEnnemi = monde.ennemi->GetPointsDeVie();
    if (vieJoueur < monde.vieJoueurPrecedente) {
        monde.dureeSecousse = 0.22f;
        monde.particulesImpact.CreerExplosion(monde.joueur->GetPosition(), 16, Color{105, 205, 255, 255});
    }
    if (vieEnnemi < monde.vieEnnemiPrecedente) {
        monde.dureeSecousse = 0.22f;
        monde.particulesImpact.CreerExplosion(monde.ennemi->GetPosition(), 16, Color{255, 95, 75, 255});
    }
    monde.vieJoueurPrecedente = vieJoueur;
    monde.vieEnnemiPrecedente = vieEnnemi;
    monde.dureeSecousse = std::max(0.0f, monde.dureeSecousse - dt);
    const float intensite = monde.dureeSecousse > 0.0f ? monde.dureeSecousse * 24.0f : 0.0f;
    camera.offset = {LARGEUR * 0.5f + std::sin(static_cast<float>(GetTime()) * 73.0f) * intensite,
                     HAUTEUR * 0.5f + std::cos(static_cast<float>(GetTime()) * 61.0f) * intensite};
}

void DessinerFondSouterrain() {
    const float temps = static_cast<float>(GetTime());
    DrawRectangleGradientV(0, 0, LARGEUR_CARTE, HAUTEUR_CARTE,
                           Color{7, 15, 31, 255}, Color{24, 31, 48, 255});

    // Lueurs lointaines : positions déterministes, scintillement léger.
    for (int i = 0; i < 76; ++i) {
        const int x = (i * 193 + 71) % LARGEUR_CARTE;
        const int y = 55 + (i * 107) % 650;
        const float pulse = 0.45f + 0.55f * (0.5f + 0.5f *
            std::sin(temps * (1.1f + static_cast<float>(i % 5) * 0.23f) + i));
        const float rayon = (i % 9 == 0 ? 2.8f : 1.3f) * pulse;
        DrawCircle(x, y, rayon, Color{112, 190, 220, static_cast<unsigned char>(70.0f + 120.0f * pulse)});
    }

    // Reliefs de cavernes en arrière-plan, masqués naturellement par le terrain.
    const Color rocheLointaine{17, 30, 49, 255};
    const Color rocheIntermediaire{23, 39, 58, 255};
    for (int i = 0; i < 8; ++i) {
        const float x = static_cast<float>(i * 370 - 100);
        const float sommet = 565.0f + static_cast<float>((i * 47) % 130);
        DrawTriangle({x, 940.0f}, {x + 185.0f, sommet}, {x + 390.0f, 940.0f},
                     (i % 2 == 0) ? rocheLointaine : rocheIntermediaire);
        DrawCircle(static_cast<int>(x + 185.0f), static_cast<int>(sommet + 95.0f),
                   22.0f + static_cast<float>(i % 3) * 7.0f,
                   Color{31, 83, 104, 28});
    }

    // Cristaux lumineux très discrets pour donner une échelle au décor.
    for (int i = 0; i < 12; ++i) {
        const float x = static_cast<float>((i * 211 + 120) % LARGEUR_CARTE);
        const float y = 675.0f + static_cast<float>((i * 53) % 105);
        const float pulse = 0.65f + 0.35f * std::sin(temps * 1.7f + i * 0.8f);
        DrawCircleV({x, y}, 8.0f * pulse, Color{40, 170, 190, 22});
        DrawCircleV({x, y}, 2.0f * pulse, Color{100, 225, 230, 115});
    }
}

void DessinerPartie(const Monde& monde, Camera2D camera) {
    BeginMode2D(camera);
    DessinerFondSouterrain();
    monde.carte->Dessiner();
    monde.grappin->Dessiner(monde.joueur->GetPosition());
    monde.particulesImpact.Dessiner();
    monde.bazooka->Dessiner();
    monde.mitraillette->Dessiner();
    monde.sniper->Dessiner();
    monde.grenade->Dessiner();
    monde.ennemi->Dessiner();
    monde.joueur->Dessiner();
    EndMode2D();
    DessinerHUD(monde);
    const Vector2 curseur = GetMousePosition();
    const float pulse = 8.0f + 2.0f * std::sin(static_cast<float>(GetTime()) * 8.0f);
    DrawCircleLines(static_cast<int>(curseur.x), static_cast<int>(curseur.y), pulse, Color{255, 225, 110, 220});
    DrawLine(static_cast<int>(curseur.x - 13), static_cast<int>(curseur.y),
             static_cast<int>(curseur.x - 5), static_cast<int>(curseur.y), RAYWHITE);
    DrawLine(static_cast<int>(curseur.x + 5), static_cast<int>(curseur.y),
             static_cast<int>(curseur.x + 13), static_cast<int>(curseur.y), RAYWHITE);
    DrawLine(static_cast<int>(curseur.x), static_cast<int>(curseur.y - 13),
             static_cast<int>(curseur.x), static_cast<int>(curseur.y - 5), RAYWHITE);
    DrawLine(static_cast<int>(curseur.x), static_cast<int>(curseur.y + 5),
             static_cast<int>(curseur.x), static_cast<int>(curseur.y + 13), RAYWHITE);
}

void DessinerOverlay(const char* titre, const char* sousTitre,
                     const char* action, Vector2 souris, bool clique) {
    DrawRectangle(0, 0, LARGEUR, HAUTEUR, Color{4, 9, 17, 190});
    DrawText(titre, 0, 205, 52, RAYWHITE);
    DrawText(sousTitre, 0, 275, 21, LIGHTGRAY);
    Bouton(action, {440, 355, 400, 68}, souris, clique);
}
}

int main() {
    InitWindow(LARGEUR, HAUTEUR, "BEASTFRONT - Native C++");
    SetTargetFPS(60);
    try {
        EtatJeu etat = EtatJeu::Menu;
        std::unique_ptr<Monde> monde;
        Camera2D camera{};
        camera.offset = {LARGEUR * 0.5f, HAUTEUR * 0.5f};
        camera.rotation = 0.0f;
        camera.zoom = 1.0f;

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            const Vector2 souris = GetMousePosition();
            const bool clique = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            if (etat == EtatJeu::Partie && IsKeyPressed(KEY_ESCAPE)) etat = EtatJeu::Pause;
            else if (etat == EtatJeu::Pause && IsKeyPressed(KEY_ESCAPE)) etat = EtatJeu::Partie;

            if (etat == EtatJeu::Partie && monde) {
                MettreAJourPartie(*monde, dt, camera);
                if (!monde->ennemi->EstVivant()) etat = EtatJeu::Victoire;
                else if (!monde->joueur->EstVivant()) etat = EtatJeu::Defaite;
            }

            BeginDrawing();
            if (etat == EtatJeu::Menu) {
                DessinerFondMenu();
                DrawText("Un champ de bataille. Un seul survivant.", (LARGEUR - MeasureText("Un champ de bataille. Un seul survivant.", 20)) / 2, 315, 20, LIGHTGRAY);
                if (Bouton("JOUER", {440, 390, 400, 68}, souris, clique) ||
                    IsKeyPressed(KEY_ENTER)) {
                    monde = std::make_unique<Monde>();
                    etat = EtatJeu::Partie;
                }
                DrawText("C++17  |  RAYLIB  |  TERRAIN DESTRUCTIBLE", (LARGEUR - MeasureText("C++17  |  RAYLIB  |  TERRAIN DESTRUCTIBLE", 17)) / 2, 650, 17, GRAY);
            } else if (monde) {
                DessinerPartie(*monde, camera);
                if (etat == EtatJeu::Pause) {
                    DessinerOverlay("PAUSE", "La partie est suspendue.",
                                    "REPRENDRE", souris, clique);
                    if (CheckCollisionPointRec(souris, {440, 355, 400, 68}) && clique)
                        etat = EtatJeu::Partie;
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                } else if (etat == EtatJeu::Victoire) {
                    DessinerOverlay("VICTOIRE !", "L'adversaire a ete elimine.",
                                    "REJOUER", souris, clique);
                    if (CheckCollisionPointRec(souris, {440, 355, 400, 68}) && clique) {
                        monde = std::make_unique<Monde>();
                        etat = EtatJeu::Partie;
                    }
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                } else if (etat == EtatJeu::Defaite) {
                    DessinerOverlay("DEFAITE", "Tu as ete elimine. Reprends le combat.",
                                    "REESSAYER", souris, clique);
                    if (CheckCollisionPointRec(souris, {440, 355, 400, 68}) && clique) {
                        monde = std::make_unique<Monde>();
                        etat = EtatJeu::Partie;
                    }
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                }
            }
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
