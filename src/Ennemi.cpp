#include "Ennemi.h"
#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>

Ennemi::Ennemi(Vector2 p)
    : Combattant(p, 15.0f, 70.0f), vitesseMouvement_{0.0f, 0.0f},
      vitesse_(105.0f), gravite_(900.0f), delaiTir_(1.0f) {}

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
        if (horsCarte || carte.EstSolide(x, y) || !cible.EstVivant()) {
            tir.degats = 0.0f;
            continue;
        }
        const Vector2 p = cible.GetPosition();
        const float dx = p.x - tir.position.x;
        const float dy = p.y - tir.position.y;
        if (dx * dx + dy * dy <= 15.0f * 15.0f) {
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

    vitesseMouvement_.x = direction * vitesse_ + impulsionCombat_.x;
    impulsionCombat_.x = 0.0f;
    vitesseMouvement_.y = std::min(vitesseMouvement_.y + gravite_ * dt
                                   + impulsionCombat_.y, 760.0f);
    impulsionCombat_.y = 0.0f;

    const float deplacementX = vitesseMouvement_.x * dt;
    const int pasX = std::max(1, static_cast<int>(std::ceil(std::abs(deplacementX) / 4.0f)));
    for (int i = 0; i < pasX; ++i) {
        Vector2 suivante = position_;
        suivante.x += deplacementX / static_cast<float>(pasX);
        if (Collision(carte, suivante)) {
            vitesseMouvement_.x = 0.0f;
            break;
        }
        position_.x = suivante.x;
    }

    const float deplacementY = vitesseMouvement_.y * dt;
    const int pasY = std::max(1, static_cast<int>(std::ceil(std::abs(deplacementY) / 4.0f)));
    for (int i = 0; i < pasY; ++i) {
        Vector2 suivante = position_;
        suivante.y += deplacementY / static_cast<float>(pasY);
        if (Collision(carte, suivante)) {
            vitesseMouvement_.y = 0.0f;
            break;
        }
        position_.y = suivante.y;
    }

    delaiTir_ -= dt;
    const float distanceCarree = dx * dx +
        (ciblePosition.y - position_.y) * (ciblePosition.y - position_.y);
    if (cible.EstVivant() && distanceCarree < 620.0f * 620.0f && delaiTir_ <= 0.0f)
        TirerSur(ciblePosition);

    MettreAJourTirs(dt, carte, cible);
}

void Ennemi::Dessiner() const {
    const float temps = static_cast<float>(GetTime());
    const float pulsation = 0.5f + 0.5f * std::sin(temps * 4.0f);
    const float vie = std::clamp(GetPointsDeVie() / 70.0f, 0.0f, 1.0f);
    const Color couleur = EstVivant()
        ? Color{static_cast<unsigned char>(205 + pulsation * 25.0f), 75, 82, 255}
        : DARKGRAY;

    DrawCircleV(position_, rayon_ + 4.0f,
                Color{125, 35, 48, static_cast<unsigned char>(55 + pulsation * 55.0f)});
    for (int i = 2; i >= 1; --i) {
        const float recul = static_cast<float>(i) * 8.0f;
        const float ondulation = std::sin(temps * 6.0f - i * 0.9f) * 2.5f;
        DrawCircleV({position_.x + recul, position_.y + ondulation},
                    rayon_ - i * 2.0f, Color{150, 52, 62, 255});
    }
    DrawCircleV(position_, rayon_, couleur);
    if (EstEnFlash())
        DrawCircleV(position_, rayon_ + 2.0f, Color{255, 235, 220, 180});
    DrawCircleV({position_.x - 4.0f, position_.y - 2.0f}, 2.5f, WHITE);
    DrawCircleV({position_.x + 4.0f, position_.y - 2.0f}, 2.5f, WHITE);

    const int barreX = static_cast<int>(position_.x - 25.0f);
    const int barreY = static_cast<int>(position_.y - 34.0f);
    DrawRectangle(barreX, barreY, 50, 7, Color{25, 28, 34, 235});
    DrawRectangle(barreX + 1, barreY + 1, static_cast<int>(48.0f * vie), 5,
                  vie > 0.5f ? RED : (vie > 0.25f ? ORANGE : MAROON));
    DrawRectangleLines(barreX, barreY, 50, 7, Color{235, 220, 220, 220});
    for (const Tir& tir : tirs_) {
        const float longueur = std::sqrt(tir.vitesse.x * tir.vitesse.x + tir.vitesse.y * tir.vitesse.y);
        if (longueur > 0.001f) {
            const Vector2 arriere{tir.position.x - tir.vitesse.x / longueur * 13.0f,
                                  tir.position.y - tir.vitesse.y / longueur * 13.0f};
            DrawLineEx(arriere, tir.position, 2.5f, Color{255, 75, 70, 150});
        }
        DrawCircleV(tir.position, 4.0f, Color{255, 105, 90, 255});
        DrawCircleV(tir.position, 1.5f, RAYWHITE);
    }
}