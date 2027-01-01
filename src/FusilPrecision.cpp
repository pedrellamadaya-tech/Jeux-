#include "FusilPrecision.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include <algorithm>
#include <cmath>

FusilPrecision::FusilPrecision() : Arme(55.0f, 1100.0f), delai_(0.0f) {}

void FusilPrecision::Tirer(Vector2 origine, Vector2 direction) {
    if (delai_ > 0.0f) return;
    const float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (longueur <= 0.001f) return;
    tirs_.push_back({origine, {direction.x / longueur * 1450.0f,
                              direction.y / longueur * 1450.0f}, 0.0f, true});
    delai_ = 0.85f;
}

void FusilPrecision::MettreAJour(float dt, CarteDestructible& carte) {
    MettreAJour(dt, carte, {});
}

void FusilPrecision::MettreAJour(float dt, CarteDestructible& carte,
                                 const std::vector<Combattant*>& combattants) {
    delai_ = std::max(0.0f, delai_ - dt);
    for (Tir& tir : tirs_) {
        if (!tir.actif) continue;
        const Vector2 depart = tir.position;
        const float dx = tir.vitesse.x * dt, dy = tir.vitesse.y * dt;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int pas = std::max(1, static_cast<int>(std::ceil(distance / 2.0f)));
        for (int i = 1; i <= pas && tir.actif; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(pas);
            const Vector2 p{depart.x + dx * t, depart.y + dy * t};
            tir.parcourue += distance / static_cast<float>(pas);
            if (tir.parcourue >= portee_ || p.x < 0 || p.x >= carte.GetLargeur() ||
                p.y < 0 || p.y >= carte.GetHauteur() ||
                carte.EstSolide(static_cast<int>(p.x), static_cast<int>(p.y))) {
                tir.actif = false;
                break;
            }
            for (Combattant* cible : combattants) {
                if (cible == nullptr || !cible->EstVivant()) continue;
                const Vector2 c = cible->GetPosition();
                const float ex = c.x - p.x, ey = c.y - p.y;
                if (ex * ex + ey * ey <= 16.0f * 16.0f) {
                    cible->RecevoirDegats(degats_, depart);
                    tir.actif = false;
                    break;
                }
            }
            tir.position = p;
        }
    }
    tirs_.erase(std::remove_if(tirs_.begin(), tirs_.end(),
        [](const Tir& tir) { return !tir.actif; }), tirs_.end());
}

void FusilPrecision::Dessiner() const {
    for (const Tir& tir : tirs_) {
        const float longueur = std::sqrt(tir.vitesse.x * tir.vitesse.x + tir.vitesse.y * tir.vitesse.y);
        if (longueur > 0.001f) {
            const Vector2 arriere{tir.position.x - tir.vitesse.x / longueur * 34.0f,
                                  tir.position.y - tir.vitesse.y / longueur * 34.0f};
            DrawLineEx(arriere, tir.position, 3.0f, Color{90, 190, 255, 190});
        }
        DrawCircleV(tir.position, 3.0f, WHITE);
    }
}