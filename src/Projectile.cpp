#include "Projectile.h"\n#include <cmath>

Projectile::Projectile(Vector2 p, Vector2 v)
    : position_(p), vitesse_(v), actif_(true) {}
void Projectile::MettreAJour(float dt) {
    if (!actif_) return;
    vitesse_.y += 360.0f * dt;
    position_.x += vitesse_.x * dt;
    position_.y += vitesse_.y * dt;
}
void Projectile::Dessiner() const {
    if (!actif_) return;
    const float longueur = std::sqrt(vitesse_.x * vitesse_.x + vitesse_.y * vitesse_.y);
    if (longueur > 0.001f) {
        const Vector2 arriere{position_.x - vitesse_.x / longueur * 24.0f,
                              position_.y - vitesse_.y / longueur * 24.0f};
        DrawLineEx(arriere, position_, 5.0f, Color{255, 112, 35, 155});
    }
    DrawCircleV(position_, 5.0f, ORANGE);
    DrawCircleV({position_.x - 1.5f, position_.y - 1.5f}, 1.5f, YELLOW);
}
bool Projectile::EstActif() const noexcept { return actif_; }
void Projectile::Desactiver() noexcept { actif_ = false; }
Vector2 Projectile::GetPosition() const noexcept { return position_; }
