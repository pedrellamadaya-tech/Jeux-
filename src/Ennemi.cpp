#include "Ennemi.h"
#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>

Ennemi::Ennemi(Vector2 p)
    : Combattant(p, 15.0f, 70.0f), vitesse_(105.0f), gravite_(900.0f), auSol_(false) {}

bool Ennemi::Collision(const CarteDestructible& carte, Vector2 c) const {
    constexpr int points = 12;
    for (int i = 0; i < points; ++i) {
        const float a = static_cast<float>(i) * (2.0f * PI / points);
        if (carte.EstSolide(static_cast<int>(c.x + std::cos(a) * rayon_),
                            static_cast<int>(c.y + std::sin(a) * rayon_))) return true;
    }
    return false;
}

void Ennemi::MettreAJour(float dt, const CarteDestructible& carte, Vector2 cible) {
    if (!EstVivant()) return;
    const float dx = cible.x - position_.x;
    const float direction = std::abs(dx) < 24.0f ? 0.0f : (dx < 0.0f ? -1.0f : 1.0f);
    const float vitesseX = direction * vitesse_ + impulsionCombat_.x;
    impulsionCombat_.x = 0.0f;
    const float vitesseY = std::min(impulsionCombat_.y + gravite_ * dt, 760.0f);
    impulsionCombat_.y = 0.0f;

    Vector2 horizontale{position_.x + vitesseX * dt, position_.y};
    if (!Collision(carte, horizontale)) position_.x = horizontale.x;
    Vector2 verticale{position_.x, position_.y + vitesseY * dt};
    auSol_ = false;
    if (Collision(carte, verticale)) auSol_ = vitesseY > 0.0f;
    else position_.y = verticale.y;
    (void)auSol_;
}

void Ennemi::Dessiner() const {
    const Color couleur = EstVivant() ? Color{205, 75, 82, 255} : DARKGRAY;
    DrawCircleV(position_, rayon_, couleur);
    DrawCircleV({position_.x - 4.0f, position_.y - 2.0f}, 2.0f, WHITE);
    DrawCircleV({position_.x + 4.0f, position_.y - 2.0f}, 2.0f, WHITE);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25), 44, 5, DARKGRAY);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25),
                  static_cast<int>(44.0f * GetPointsDeVie() / 70.0f), 5, RED);
}