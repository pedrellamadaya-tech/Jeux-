#include "Combattant.h"
#include <algorithm>
#include <cmath>

Combattant::Combattant(Vector2 position, float rayon, float pointsDeVie)
    : position_(position), rayon_(rayon), pointsDeVie_(pointsDeVie),
      impulsionCombat_{0.0f, 0.0f}, finFlash_(0.0) {}

void Combattant::RecevoirDegats(float degats, Vector2 origine) noexcept {
    if (!EstVivant() || degats <= 0.0f) return;
    pointsDeVie_ = std::max(0.0f, pointsDeVie_ - degats);
    finFlash_ = GetTime() + 0.14;
    const Vector2 ecart{position_.x - origine.x, position_.y - origine.y};
    const float longueur = std::sqrt(ecart.x * ecart.x + ecart.y * ecart.y);
    if (longueur > 0.001f) {
        const float force = std::min(340.0f, degats * 3.2f);
        impulsionCombat_.x += ecart.x / longueur * force;
        impulsionCombat_.y += ecart.y / longueur * force - force * 0.35f;
    }
}

bool Combattant::EstVivant() const noexcept { return pointsDeVie_ > 0.0f; }
float Combattant::GetPointsDeVie() const noexcept { return pointsDeVie_; }
Vector2 Combattant::GetPosition() const noexcept { return position_; }
bool Combattant::EstEnFlash() const noexcept { return GetTime() < finFlash_; }