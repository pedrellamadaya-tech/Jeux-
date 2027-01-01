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

float CalculerEchelleEcran() {
    const float largeur = static_cast<float>(std::max(1, GetScreenWidth()));
    const float hauteur = static_cast<float>(std::max(1, GetScreenHeight()));
    return std::min(largeur / LARGEUR, hauteur / HAUTEUR);
}

Vector2 ConvertirVersInterface(Vector2 pointEcran) {
    const float echelle = CalculerEchelleEcran();
    const float decalageX = (static_cast<float>(GetScreenWidth()) - LARGEUR * echelle) * 0.5f;
    const float decalageY = (static_cast<float>(GetScreenHeight()) - HAUTEUR * echelle) * 0.5f;
    return {(pointEcran.x - decalageX) / echelle,
            (pointEcran.y - decalageY) / echelle};
}

Camera2D CreerCameraInterface() {
    const float echelle = CalculerEchelleEcran();
    Camera2D camera{};
    camera.target = {0.0f, 0.0f};
    camera.offset = {
        (static_cast<float>(GetScreenWidth()) - LARGEUR * echelle) * 0.5f,
        (static_cast<float>(GetScreenHeight()) - HAUTEUR * echelle) * 0.5f
    };
    camera.rotation = 0.0f;
    camera.zoom = echelle;
    return camera;
}

struct CommandesTactiles {
    float direction = 0.0f;
    bool sauter = false;
    bool tirer = false;
    bool grappin = false;
    bool viseeActive = false;
    Vector2 viseeEcran{0.0f, 0.0f};
};

bool ToucheDansRectangle(Rectangle zone) {
    const int nombre = GetTouchPointCount();
    for (int i = 0; i < nombre; ++i) {
        if (CheckCollisionPointRec(ConvertirVersInterface(GetTouchPosition(i)), zone)) return true;
    }
    return false;
}

bool Bouton(const char* texte, Rectangle zone, Vector2 souris, bool clique) {
    const bool tactile = ToucheDansRectangle(zone);
    const bool survole = CheckCollisionPointRec(souris, zone) || tactile;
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

CommandesTactiles LireCommandesTactiles() {
    CommandesTactiles commandes;
    const Vector2 centreJoystick{112.0f, 590.0f};
    constexpr float rayonJoystick = 82.0f;
    const Rectangle zoneJoystick{20.0f, 485.0f, 190.0f, 205.0f};
    const Rectangle zoneTir{1080.0f, 455.0f, 175.0f, 115.0f};
    const Rectangle zoneGrappin{925.0f, 590.0f, 135.0f, 105.0f};
    const Rectangle zoneSaut{1090.0f, 590.0f, 165.0f, 105.0f};
    const Rectangle zoneArmes{790.0f, 18.0f, 470.0f, 58.0f};

    for (int i = 0; i < GetTouchPointCount(); ++i) {
        const Vector2 point = ConvertirVersInterface(GetTouchPosition(i));
        if (CheckCollisionPointRec(point, zoneJoystick)) {
            const float dx = point.x - centreJoystick.x;
            commandes.direction = std::clamp(dx / rayonJoystick, -1.0f, 1.0f);
        } else if (CheckCollisionPointRec(point, zoneTir)) {
            commandes.tirer = true;
        } else if (CheckCollisionPointRec(point, zoneGrappin)) {
            commandes.grappin = true;
        } else if (CheckCollisionPointRec(point, zoneSaut)) {
            commandes.sauter = true;
        } else if (point.x > 610.0f && point.y > 85.0f &&
                   !CheckCollisionPointRec(point, zoneArmes)) {
            commandes.viseeActive = true;
            commandes.viseeEcran = GetTouchPosition(i);
        }
    }
    return commandes;
}

void DessinerCommandesTactiles(const CommandesTactiles& commandes) {
    const Vector2 centre{112.0f, 590.0f};
    DrawCircleV(centre, 82.0f, Color{12, 22, 34, 115});
    DrawCircleLines(static_cast<int>(centre.x), static_cast<int>(centre.y),
                    82.0f, Color{160, 205, 220, 145});
    DrawCircleV({centre.x + commandes.direction * 48.0f, centre.y},
                29.0f, Color{110, 175, 205, 190});
    DrawText("DEPLACER", 58, 681, 13, Color{205, 220, 230, 190});

    const Rectangle tir{1080.0f, 455.0f, 175.0f, 115.0f};
    const Rectangle grappin{925.0f, 590.0f, 135.0f, 105.0f};
    const Rectangle saut{1090.0f, 590.0f, 165.0f, 105.0f};
    auto dessinerBouton = [](Rectangle r, const char* label, bool actif, Color base) {
        DrawRectangleRounded(r, 0.3f, 8, actif ? Color{105, 175, 205, 220} : base);
        DrawRectangleRoundedLines(r, 0.3f, 8, Color{205, 230, 240, 200});
        const int taille = 20;
        DrawText(label, static_cast<int>(r.x + (r.width - MeasureText(label, taille)) * 0.5f),
                 static_cast<int>(r.y + (r.height - taille) * 0.5f), taille, RAYWHITE);
    };
    dessinerBouton(tir, "TIR", commandes.tirer, Color{145, 65, 55, 185});
    dessinerBouton(grappin, "GRAPPIN", commandes.grappin, Color{55, 100, 145, 185});
    dessinerBouton(saut, "SAUT", commandes.sauter, Color{65, 125, 85, 185});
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
#if defined(PLATFORM_ANDROID)
    DrawText("JOYSTICK : BOUGER   BOUTON : SAUTER", 26, 54, 16, LIGHTGRAY);
    DrawText("ZONE DROITE : VISER   TIR / GRAPPIN : MAINTENIR", 26, 78, 16, LIGHTGRAY);
    DrawText("SELECTION DES ARMES : BANDEAU EN HAUT A DROITE", 26, 102, 15, LIGHTGRAY);
#else
    DrawText("A/D ou fleches : bouger   ESPACE : sauter", 26, 54, 16, LIGHTGRAY);
    DrawText("CLIC GAUCHE : tirer   CLIC DROIT : grappin", 26, 78, 16, LIGHTGRAY);
    DrawText("1 Bazooka | 2 Mitraillette | 3 Sniper | 4 Grenade", 26, 102, 16, LIGHTGRAY);
#endif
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

void DessinerSelecteurArmes(const Monde& monde) {
    const char* noms[4] = {"1 BAZ", "2 MIT", "3 SNI", "4 GRE"};
    for (int i = 0; i < 4; ++i) {
        const Rectangle r{790.0f + i * 118.0f, 18.0f, 108.0f, 58.0f};
        const Color fond = monde.armeSelectionnee == i
            ? Color{145, 111, 42, 230} : Color{12, 22, 34, 190};
        DrawRectangleRounded(r, 0.2f, 6, fond);
        DrawRectangleRoundedLines(r, 0.2f, 6, Color{180, 205, 220, 190});
        DrawText(noms[i], static_cast<int>(r.x + 12), static_cast<int>(r.y + 20),
                 17, RAYWHITE);
    }
}

void MettreAJourPartie(Monde& monde, float dt, Camera2D& camera,
                       const CommandesTactiles& tactile) {
    camera.target = monde.joueur->GetPosition();
    camera.target.x = std::clamp(camera.target.x, LARGEUR * 0.5f,
                                 LARGEUR_CARTE - LARGEUR * 0.5f);
    camera.target.y = std::clamp(camera.target.y, HAUTEUR * 0.5f,
                                 HAUTEUR_CARTE - HAUTEUR * 0.5f);

    monde.joueur->MettreAJour(dt, *monde.carte, camera, tactile.direction,
                              tactile.sauter, tactile.viseeEcran, tactile.viseeActive);
    monde.grappin->MettreAJour(dt, *monde.joueur, *monde.carte, tactile.grappin);
    monde.ennemi->MettreAJour(dt, *monde.carte, *monde.joueur);

    if (IsKeyPressed(KEY_ONE)) monde.armeSelectionnee = 0;
    if (IsKeyPressed(KEY_TWO)) monde.armeSelectionnee = 1;
    if (IsKeyPressed(KEY_THREE)) monde.armeSelectionnee = 2;
    if (IsKeyPressed(KEY_FOUR)) monde.armeSelectionnee = 3;
    const Rectangle zonesArmes[4] = {
        {790.0f, 18.0f, 108.0f, 58.0f}, {908.0f, 18.0f, 108.0f, 58.0f},
        {1026.0f, 18.0f, 108.0f, 58.0f}, {1144.0f, 18.0f, 108.0f, 58.0f}
    };
    for (int i = 0; i < 4; ++i)
        if (ToucheDansRectangle(zonesArmes[i])) monde.armeSelectionnee = i;

    std::vector<Combattant*> combattants{monde.joueur.get(), monde.ennemi.get()};
    if (monde.joueur->EstVivant() &&
        (IsMouseButtonDown(MOUSE_BUTTON_LEFT) || tactile.tirer)) {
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
    const float echelle = CalculerEchelleEcran();
    camera.zoom = echelle;
    camera.offset = {GetScreenWidth() * 0.5f +
                         std::sin(static_cast<float>(GetTime()) * 73.0f) * intensite * echelle,
                     GetScreenHeight() * 0.5f +
                         std::cos(static_cast<float>(GetTime()) * 61.0f) * intensite * echelle};
}

void DessinerFondSouterrain() {
    const float temps = static_cast<float>(GetTime());
    DrawRectangleGradientV(0, 0, LARGEUR_CARTE, HAUTEUR_CARTE,
                           Color{7, 15, 31, 255}, Color{24, 31, 48, 255});
    for (int i = 0; i < 76; ++i) {
        const int x = (i * 193 + 71) % LARGEUR_CARTE;
        const int y = 55 + (i * 107) % 650;
        const float pulse = 0.45f + 0.55f * (0.5f + 0.5f *
            std::sin(temps * (1.1f + static_cast<float>(i % 5) * 0.23f) + i));
        const float rayon = (i % 9 == 0 ? 2.8f : 1.3f) * pulse;
        DrawCircle(x, y, rayon, Color{112, 190, 220, static_cast<unsigned char>(70.0f + 120.0f * pulse)});
    }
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
    for (int i = 0; i < 12; ++i) {
        const float x = static_cast<float>((i * 211 + 120) % LARGEUR_CARTE);
        const float y = 675.0f + static_cast<float>((i * 53) % 105);
        const float pulse = 0.65f + 0.35f * std::sin(temps * 1.7f + i * 0.8f);
        DrawCircleV({x, y}, 8.0f * pulse, Color{40, 170, 190, 22});
        DrawCircleV({x, y}, 2.0f * pulse, Color{100, 225, 230, 115});
    }
}

void DessinerPartie(const Monde& monde, Camera2D camera,
                    const CommandesTactiles& tactile) {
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
    BeginMode2D(CreerCameraInterface());
    DessinerHUD(monde);
    DessinerSelecteurArmes(monde);
    DessinerCommandesTactiles(tactile);
    if (!tactile.viseeActive) {
        const Vector2 curseur = ConvertirVersInterface(GetMousePosition());
        const float pulse = 8.0f + 2.0f * std::sin(static_cast<float>(GetTime()) * 8.0f);
        DrawCircleLines(static_cast<int>(curseur.x), static_cast<int>(curseur.y), pulse, Color{255, 225, 110, 220});
        DrawLine(static_cast<int>(curseur.x - 13), static_cast<int>(curseur.y),
                 static_cast<int>(curseur.x - 5), static_cast<int>(curseur.y), RAYWHITE);
        DrawLine(static_cast<int>(curseur.x + 5), static_cast<int>(curseur.y),
                 static_cast<int>(curseur.x + 13), static_cast<int>(curseur.y), RAYWHITE);
    } else {
        const Vector2 viseeInterface = ConvertirVersInterface(tactile.viseeEcran);
        DrawCircleLines(static_cast<int>(viseeInterface.x),
                        static_cast<int>(viseeInterface.y), 12.0f,
                        Color{255, 225, 110, 220});
    }
    EndMode2D();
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
        camera.offset = {GetScreenWidth() * 0.5f, GetScreenHeight() * 0.5f};
        camera.rotation = 0.0f;
        camera.zoom = CalculerEchelleEcran();

        while (!WindowShouldClose()) {
            const float dt = GetFrameTime();
            const Vector2 souris = ConvertirVersInterface(GetMousePosition());
            const bool clique = IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
                                GetTouchPointCount() > 0;
            const CommandesTactiles tactile = LireCommandesTactiles();
            if (etat == EtatJeu::Partie && IsKeyPressed(KEY_ESCAPE)) etat = EtatJeu::Pause;
            else if (etat == EtatJeu::Pause && IsKeyPressed(KEY_ESCAPE)) etat = EtatJeu::Partie;

            if (etat == EtatJeu::Partie && monde) {
                MettreAJourPartie(*monde, dt, camera, tactile);
                if (!monde->ennemi->EstVivant()) etat = EtatJeu::Victoire;
                else if (!monde->joueur->EstVivant()) etat = EtatJeu::Defaite;
            }

            BeginDrawing();
            if (etat == EtatJeu::Menu) {
                BeginMode2D(CreerCameraInterface());
                DessinerFondMenu();
                DrawText("Un champ de bataille. Un seul survivant.", (LARGEUR - MeasureText("Un champ de bataille. Un seul survivant.", 20)) / 2, 315, 20, LIGHTGRAY);
                if (Bouton("JOUER", {440, 390, 400, 68}, souris, clique) ||
                    IsKeyPressed(KEY_ENTER)) {
                    monde = std::make_unique<Monde>();
                    etat = EtatJeu::Partie;
                }
                DrawText("C++17  |  RAYLIB  |  TERRAIN DESTRUCTIBLE", (LARGEUR - MeasureText("C++17  |  RAYLIB  |  TERRAIN DESTRUCTIBLE", 17)) / 2, 650, 17, GRAY);
                EndMode2D();
            } else if (monde) {
                DessinerPartie(*monde, camera, tactile);
                if (etat == EtatJeu::Pause) {
                    BeginMode2D(CreerCameraInterface());
                    DessinerOverlay("PAUSE", "La partie est suspendue.",
                                    "REPRENDRE", souris, clique);
                    if ((CheckCollisionPointRec(souris, {440, 355, 400, 68}) &&
                         IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
                        ToucheDansRectangle({440, 355, 400, 68}))
                        etat = EtatJeu::Partie;
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                    EndMode2D();
                } else if (etat == EtatJeu::Victoire) {
                    BeginMode2D(CreerCameraInterface());
                    DessinerOverlay("VICTOIRE !", "L'adversaire a ete elimine.",
                                    "REJOUER", souris, clique);
                    if (Bouton("REJOUER", {440, 355, 400, 68}, souris, clique)) {
                        monde = std::make_unique<Monde>();
                        etat = EtatJeu::Partie;
                    }
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                    EndMode2D();
                } else if (etat == EtatJeu::Defaite) {
                    BeginMode2D(CreerCameraInterface());
                    DessinerOverlay("DEFAITE", "Tu as ete elimine. Reprends le combat.",
                                    "REESSAYER", souris, clique);
                    if (Bouton("REESSAYER", {440, 355, 400, 68}, souris, clique)) {
                        monde = std::make_unique<Monde>();
                        etat = EtatJeu::Partie;
                    }
                    if (Bouton("MENU PRINCIPAL", {440, 445, 400, 58}, souris, clique)) {
                        monde.reset();
                        etat = EtatJeu::Menu;
                    }
                    EndMode2D();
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
