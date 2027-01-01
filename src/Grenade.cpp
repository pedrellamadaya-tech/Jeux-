#include "Grenade.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include <algorithm>
#include <cmath>

Grenade::Grenade() : Arme(72.0f, 0.0f), delai_(0.0f) {}

void Grenade::Tirer(Vector2 origine, Vector2 direction) {
    if (delai_ > 0.0f) return;
    const float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (longueur <= 0.001f) return;
    const Vector2 d{direction.x / longueur, direction.y / longueur};
    bombes_.push_back({origine, {d.x * 430.0f, d.y * 430.0f - 230.0f}, 2.0f, true});
    delai_ = 0.55f;
}

void Grenade::Exploser(const Vector2& p, CarteDestructible& carte,
                       const std::vector<Combattant*>& combattants) {
    constexpr float rayon = 76.0f;
    particules_.CreerExplosion(p, 42, ORANGE);
    carte.Creuser(static_cast<int>(p.x), static_cast<int>(p.y), static_cast<int>(rayon));
    effets_.push_back({p, 0.28f});
    for (Combattant* cible : combattants) {
        if (cible == nullptr || !cible->EstVivant()) continue;
        const Vector2 c = cible->GetPosition();
        const float dx = c.x - p.x, dy = c.y - p.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        if (distance >= rayon) continue;
        cible->RecevoirDegats(degats_ * (1.0f - distance / rayon), p);
    }
}

void Grenade::MettreAJour(float dt, CarteDestructible& carte) {
    MettreAJour(dt, carte, {});
}

void Grenade::MettreAJour(float dt, CarteDestructible& carte,
                          const std::vector<Combattant*>& combattants) {
    delai_ = std::max(0.0f, delai_ - dt);
    particules_.MettreAJour(dt);
    for (Bombe& bombe : bombes_) {
        if (!bombe.active) continue;
        bombe.fusee -= dt;
        bombe.vitesse.y += 620.0f * dt;
        const Vector2 suivante{bombe.position.x + bombe.vitesse.x * dt,
                               bombe.position.y + bombe.vitesse.y * dt};
        const bool horsCarte = suivante.x < 2 || suivante.x >= carte.GetLargeur() - 2 ||
                               suivante.y < 2 || suivante.y >= carte.GetHauteur() - 2;
        const bool impact = !horsCarte && carte.EstSolide(static_cast<int>(suivante.x),
                                                          static_cast<int>(suivante.y));
        if (impact) {
            bombe.position = {bombe.position.x, bombe.position.y - 2.0f};
            bombe.vitesse.x *= -0.58f;
            bombe.vitesse.y *= -0.48f;
        } else if (horsCarte) {
            bombe.active = false;
        } else {
            bombe.position = suivante;
        }
        if (bombe.fusee <= 0.0f && bombe.active) {
            Exploser(bombe.position, carte, combattants);
            bombe.active = false;
        }
    }
    bombes_.erase(std::remove_if(bombes_.begin(), bombes_.end(),
        [](const Bombe& b) { return !b.active; }), bombes_.end());
    for (Effet& effet : effets_) effet.tempsRestant -= dt;
    effets_.erase(std::remove_if(effets_.begin(), effets_.end(),
        [](const Effet& e) { return e.tempsRestant <= 0.0f; }), effets_.end());
}

void Grenade::Dessiner() const {
    for (const Bombe& bombe : bombes_) {
        DrawCircleV(bombe.position, 7.0f, DARKGREEN);
        DrawCircleLines(static_cast<int>(bombe.position.x), static_cast<int>(bombe.position.y),
                        7.0f, LIME);
    }
    for (const Effet& effet : effets_) {
        const float progression = effet.tempsRestant / 0.28f;
        const float rayon = 76.0f * (1.0f - progression) + 10.0f;
        DrawCircleLines(static_cast<int>(effet.position.x), static_cast<int>(effet.position.y),
                        rayon, ORANGE);
        DrawCircleLines(static_cast<int>(effet.position.x), static_cast<int>(effet.position.y),
                        rayon * 0.68f, YELLOW);
    }
    particules_.Dessiner();
}
