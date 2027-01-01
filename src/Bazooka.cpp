#include "Bazooka.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include <algorithm>
#include <cmath>

Bazooka::Bazooka()
    : Arme(100.0f, 900.0f), vitesseProjectile_(560.0f),
      cadence_(0.72f), tempsAvantTir_(0.0f), rayonExplosion_(58) {}

void Bazooka::Tirer(Vector2 origine, Vector2 direction) {
    if (tempsAvantTir_ > 0.0f) return;
    const float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (longueur <= 0.001f) return;
    projectiles_.emplace_back(origine, Vector2{direction.x / longueur * vitesseProjectile_,
                                               direction.y / longueur * vitesseProjectile_});
    tempsAvantTir_ = cadence_;
}

void Bazooka::Exploser(Vector2 p, CarteDestructible& carte,
                       const std::vector<Combattant*>& combattants) {
    particules_.CreerExplosion(p, 34, ORANGE);
    carte.Creuser(static_cast<int>(std::round(p.x)), static_cast<int>(std::round(p.y)), rayonExplosion_);
    for (Combattant* combattant : combattants) {
        if (combattant == nullptr || !combattant->EstVivant()) continue;
        const Vector2 c = combattant->GetPosition();
        const float dx = c.x - p.x, dy = c.y - p.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        if (distance >= static_cast<float>(rayonExplosion_)) continue;
        const float facteur = 1.0f - distance / static_cast<float>(rayonExplosion_);
        combattant->RecevoirDegats(degats_ * facteur, p);
    }
}

void Bazooka::MettreAJour(float dt, CarteDestructible& carte) {
    MettreAJour(dt, carte, {});
}

void Bazooka::MettreAJour(float dt, CarteDestructible& carte,
                          const std::vector<Combattant*>& combattants) {
    tempsAvantTir_ = std::max(0.0f, tempsAvantTir_ - dt);
    particules_.MettreAJour(dt);
    for (Projectile& projectile : projectiles_) {
        if (!projectile.EstActif()) continue;
        const Vector2 depart = projectile.GetPosition();
        projectile.MettreAJour(dt);
        const Vector2 arrivee = projectile.GetPosition();
        const float dx = arrivee.x - depart.x, dy = arrivee.y - depart.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int pas = std::max(1, static_cast<int>(std::ceil(distance / 3.0f)));
        bool impact = false;
        Vector2 pointImpact = arrivee;
        for (int i = 1; i <= pas; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(pas);
            const Vector2 point{depart.x + dx * t, depart.y + dy * t};
            const bool horsCarte = point.x < 0.0f || point.x >= carte.GetLargeur() ||
                                   point.y < 0.0f || point.y >= carte.GetHauteur();
            if (horsCarte) { projectile.Desactiver(); break; }
            if (carte.EstSolide(static_cast<int>(point.x), static_cast<int>(point.y))) {
                impact = true; pointImpact = point; break;
            }
        }
        if (impact) {
            Exploser(pointImpact, carte, combattants);
            projectile.Desactiver();
        }
    }
    projectiles_.erase(std::remove_if(projectiles_.begin(), projectiles_.end(),
        [](const Projectile& p) { return !p.EstActif(); }), projectiles_.end());
}

void Bazooka::Dessiner() const {
    for (const Projectile& projectile : projectiles_) projectile.Dessiner();
    particules_.Dessiner();
}