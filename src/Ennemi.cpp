#include "Ennemi.h"
#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>

Ennemi::Ennemi(Vector2 p)
    : Combattant(p, 15.0f, 70.0f), vitesse_(105.0f), gravite_(900.0f),
      delaiTir_(1.0f) {}

bool Ennemi::Collision(const CarteDestructible& carte, Vector2 c) const {
    constexpr int points = 12;
    for (int i = 0; i < points; ++i) {
        const float a = static_cast<float>(i) * (2.0f * PI / points);
        if (carte.EstSolide(static_cast<int>(c.x + std::cos(a) * rayon_),
                            static_cast<int>(c.y + std::sin(a) * rayon_))) return true;
    }
    return false;
}

void Ennemi::TirerSur(Vector2 cible) {
    const Vector2 origine{position_.x, position_.y - 3.0f};
    const Vector2 delta{cible.x - origine.x, cible.y - origine.y};
    const float longueur = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (longueur <= 0.001f) return;
    constexpr float vitesseTir = 350.0f;
    tirs_.push_back({origine,
        {delta.x / longueur * vitesseTir, delta.y / longueur * vitesseTir}, 12.0f});
    delaiTir_ = 1.8f;
}

void Ennemi::MettreAJourTirs(float dt, const CarteDestructible& carte, Combattant& cible) {
    for (Tir& tir : tirs_) {
        tir.vitesse.y += 180.0f * dt;
        tir.position.x += tir.vitesse.x * dt;
        tir.position.y += tir.vitesse.y * dt;
        const int x = static_cast<int>(tir.position.x);
        const int y = static_cast<int>(tir.position.y);
        const bool horsCarte = x < 0 || x >= carte.GetLargeur() ||
                               y < 0 || y >= carte.GetHauteur();
        if (horsCarte || carte.EstSolide(x, y)) {
            tir.degats = 0.0f;
            continue;
        }
        if (!cible.EstVivant()) {
            tir.degats = 0.0f;
            continue;
        }
        const Vector2 p = cible.GetPosition();
        const float dx = p.x - tir.position.x;
        const float dy = p.y - tir.position.y;
        const float rayonImpact = 15.0f;
        if (dx * dx + dy * dy <= rayonImpact * rayonImpact) {
            cible.RecevoirDegats(tir.degats, tir.position);
            tir.degats = 0.0f;
        }
    }
    tirs_.erase(std::remove_if(tirs_.begin(), tirs_.end(),
        [](const Tir& tir) { return tir.degats <= 0.0f; }), tirs_.end());
}

void Ennemi::MettreAJour(float dt, const CarteDestructible& carte, Combattant& cible) {
    if (!EstVivant()) return;
    const Vector2 ciblePosition = cible.GetPosition();
    const float dx = ciblePosition.x - position_.x;
    const float direction = std::abs(dx) < 24.0f ? 0.0f : (dx < 0.0f ? -1.0f : 1.0f);
    const float vitesseX = direction * vitesse_ + impulsionCombat_.x;
    impulsionCombat_.x = 0.0f;
    const float vitesseY = std::min(impulsionCombat_.y + gravite_ * dt, 760.0f);
    impulsionCombat_.y = 0.0f;

    Vector2 horizontale{position_.x + vitesseX * dt, position_.y};
    if (!Collision(carte, horizontale)) position_.x = horizontale.x;
    Vector2 verticale{position_.x, position_.y + vitesseY * dt};
    if (!Collision(carte, verticale)) position_.y = verticale.y;

    delaiTir_ -= dt;
    const float distanceCarree = dx * dx +
        (ciblePosition.y - position_.y) * (ciblePosition.y - position_.y);
    if (cible.EstVivant() && distanceCarree < 620.0f * 620.0f && delaiTir_ <= 0.0f)
        TirerSur(ciblePosition);

    MettreAJourTirs(dt, carte, cible);
}

void Ennemi::Dessiner() const {
    const Color couleur = EstVivant() ? Color{205, 75, 82, 255} : DARKGRAY;
    DrawCircleV(position_, rayon_, couleur);
    DrawCircleV({position_.x - 4.0f, position_.y - 2.0f}, 2.0f, WHITE);
    DrawCircleV({position_.x + 4.0f, position_.y - 2.0f}, 2.0f, WHITE);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25), 44, 5, DARKGRAY);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25),
                  static_cast<int>(44.0f * GetPointsDeVie() / 70.0f), 5, RED);
    for (const Tir& tir : tirs_) DrawCircleV(tir.position, 4.0f, Color{255, 105, 90, 255});
}