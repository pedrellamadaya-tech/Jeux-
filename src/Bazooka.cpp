#include "Bazooka.h"
#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>

Bazooka::Bazooka()
    : Arme(100.0f, 900.0f), vitesseProjectile_(560.0f), rayonExplosion_(58) {}

void Bazooka::Tirer(Vector2 origine, Vector2 direction) {
    const float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (longueur <= 0.001f) return;
    const Vector2 normalisee{direction.x / longueur, direction.y / longueur};
    projectiles_.emplace_back(origine,
        Vector2{normalisee.x * vitesseProjectile_, normalisee.y * vitesseProjectile_});
}

void Bazooka::Exploser(Vector2 p, CarteDestructible& carte) {
    carte.Creuser(static_cast<int>(std::round(p.x)),
                  static_cast<int>(std::round(p.y)), rayonExplosion_);
}

void Bazooka::MettreAJour(float dt, CarteDestructible& carte) {
    for (Projectile& projectile : projectiles_) {
        if (!projectile.EstActif()) continue;
        const Vector2 depart = projectile.GetPosition();
        projectile.MettreAJour(dt);
        const Vector2 arrivee = projectile.GetPosition();
        const float dx = arrivee.x - depart.x;
        const float dy = arrivee.y - depart.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int pas = std::max(1, static_cast<int>(std::ceil(distance / 3.0f)));
        bool impact = false;
        Vector2 pointImpact = arrivee;

        for (int i = 1; i <= pas; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(pas);
            const Vector2 point{depart.x + dx * t, depart.y + dy * t};
            const bool horsCarte = point.x < 0.0f ||
                point.x >= static_cast<float>(carte.GetLargeur()) ||
                point.y < 0.0f ||
                point.y >= static_cast<float>(carte.GetHauteur());
            if (horsCarte) {
                projectile.Desactiver();
                break;
            }
            if (carte.EstSolide(static_cast<int>(point.x), static_cast<int>(point.y))) {
                impact = true;
                pointImpact = point;
                break;
            }
        }
        if (impact) {
            Exploser(pointImpact, carte);
            projectile.Desactiver();
        }
    }

    projectiles_.erase(
        std::remove_if(projectiles_.begin(), projectiles_.end(),
            [](const Projectile& p) { return !p.EstActif(); }),
        projectiles_.end());
}

void Bazooka::Dessiner() const {
    for (const Projectile& projectile : projectiles_) projectile.Dessiner();
}
