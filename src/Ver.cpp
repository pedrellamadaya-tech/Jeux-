#include "Ver.h"
#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>

Ver::Ver(Vector2 p)
    : Combattant(p, 13.0f, 100.0f), vitesse_{0.0f, 0.0f},
      impulsionExterne_{0.0f, 0.0f}, directionVisee_{1.0f, 0.0f},
      vitesseDeplacement_(205.0f), puissanceSaut_(390.0f),
      gravite_(980.0f), auSol_(false) {}

bool Ver::CollisionCercle(Vector2 c, const CarteDestructible& carte) const {
    constexpr int points = 16;
    for (int i = 0; i < points; ++i) {
        const float a = static_cast<float>(i) * (2.0f * PI / points);
        const int x = static_cast<int>(std::round(c.x + std::cos(a) * rayon_));
        const int y = static_cast<int>(std::round(c.y + std::sin(a) * rayon_));
        if (carte.EstSolide(x, y)) return true;
    }
    return carte.EstSolide(static_cast<int>(std::round(c.x)),
                           static_cast<int>(std::round(c.y)));
}

void Ver::DeplacerHorizontalement(float dt, const CarteDestructible& carte) {
    const float distance = vitesse_.x * dt;
    const int pas = std::max(1, static_cast<int>(std::ceil(std::abs(distance) / 4.0f)));
    const float increment = distance / static_cast<float>(pas);
    for (int i = 0; i < pas; ++i) {
        Vector2 suivante = position_;
        suivante.x += increment;
        if (CollisionCercle(suivante, carte)) { vitesse_.x = 0.0f; return; }
        position_ = suivante;
    }
}

void Ver::DeplacerVerticalement(float dt, const CarteDestructible& carte) {
    vitesse_.y = std::min(vitesse_.y + gravite_ * dt, 850.0f);
    const float distance = vitesse_.y * dt;
    const int pas = std::max(1, static_cast<int>(std::ceil(std::abs(distance) / 4.0f)));
    const float increment = distance / static_cast<float>(pas);
    auSol_ = false;
    for (int i = 0; i < pas; ++i) {
        Vector2 suivante = position_;
        suivante.y += increment;
        if (CollisionCercle(suivante, carte)) {
            auSol_ = increment > 0.0f;
            vitesse_.y = 0.0f;
            return;
        }
        position_ = suivante;
    }
}

void Ver::ActualiserVisee(Camera2D camera) {
    const Vector2 souris = GetScreenToWorld2D(GetMousePosition(), camera);
    const Vector2 d{souris.x - position_.x, souris.y - position_.y};
    const float longueur = std::sqrt(d.x * d.x + d.y * d.y);
    if (longueur > 0.001f) directionVisee_ = {d.x / longueur, d.y / longueur};
}

void Ver::MettreAJour(float dt, const CarteDestructible& carte, Camera2D camera) {
    float direction = 0.0f;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) direction -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) direction += 1.0f;
    const float friction = auSol_ ? 0.72f : 0.985f;
    if (direction != 0.0f) vitesse_.x = direction * vitesseDeplacement_;
    else vitesse_.x *= std::pow(friction, dt * 60.0f);

    vitesse_.x += impulsionExterne_.x + impulsionCombat_.x;
    vitesse_.y += impulsionExterne_.y + impulsionCombat_.y;
    impulsionExterne_ = {0.0f, 0.0f};
    impulsionCombat_ = {0.0f, 0.0f};

    if (auSol_ && IsKeyPressed(KEY_SPACE)) {
        vitesse_.y = -puissanceSaut_;
        auSol_ = false;
    }
    DeplacerHorizontalement(dt, carte);
    DeplacerVerticalement(dt, carte);
    ActualiserVisee(camera);
}

void Ver::Dessiner() const {
    const Color couleur = EstVivant() ? Color{72, 190, 105, 255} : GRAY;
    DrawCircleV(position_, rayon_, couleur);
    DrawCircleV({position_.x + directionVisee_.x * 5.0f,
                 position_.y + directionVisee_.y * 5.0f}, 3.5f, WHITE);
    DrawLineEx(position_, {position_.x + directionVisee_.x * 34.0f,
                 position_.y + directionVisee_.y * 34.0f}, 3.0f, YELLOW);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25),
                  44, 5, DARKGRAY);
    DrawRectangle(static_cast<int>(position_.x - 22), static_cast<int>(position_.y - 25),
                  static_cast<int>(44.0f * GetPointsDeVie() / 100.0f), 5, LIME);
}

void Ver::AjouterVitesse(Vector2 impulsion) noexcept {
    impulsionExterne_.x += impulsion.x;
    impulsionExterne_.y += impulsion.y;
}
Vector2 Ver::GetDirectionVisee() const noexcept { return directionVisee_; }
