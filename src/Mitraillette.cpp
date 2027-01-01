#include "Mitraillette.h"
#include "CarteDestructible.h"
#include "Combattant.h"
#include <algorithm>
#include <cmath>

Mitraillette::Mitraillette()
    : Arme(8.0f, 720.0f), cadence_(0.105f), tempsAvantTir_(0.0f) {}

void Mitraillette::Tirer(Vector2 origine, Vector2 direction) {
    if (tempsAvantTir_ > 0.0f) return;
    const float longueur = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (longueur <= 0.001f) return;
    const Vector2 unitaire{direction.x / longueur, direction.y / longueur};
    balles_.push_back({origine, {unitaire.x * 920.0f, unitaire.y * 920.0f}, 0.0f, true});
    tempsAvantTir_ = cadence_;
}

void Mitraillette::MettreAJour(float dt, CarteDestructible& carte) {
    MettreAJour(dt, carte, {});
}

void Mitraillette::MettreAJour(float dt, CarteDestructible& carte,
                               const std::vector<Combattant*>& combattants) {
    tempsAvantTir_ = std::max(0.0f, tempsAvantTir_ - dt);
    for (Balle& balle : balles_) {
        if (!balle.active) continue;
        const Vector2 depart = balle.position;
        const float dx = balle.vitesse.x * dt;
        const float dy = balle.vitesse.y * dt;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const int pas = std::max(1, static_cast<int>(std::ceil(distance / 3.0f)));
        for (int i = 1; i <= pas && balle.active; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(pas);
            const Vector2 point{depart.x + dx * t, depart.y + dy * t};
            balle.distanceParcourue += distance / static_cast<float>(pas);
            if (balle.distanceParcourue >= portee_ || point.x < 0.0f ||
                point.x >= carte.GetLargeur() || point.y < 0.0f ||
                point.y >= carte.GetHauteur()) {
                balle.active = false;
                break;
            }
            if (carte.EstSolide(static_cast<int>(point.x), static_cast<int>(point.y))) {
                balle.active = false;
                break;
            }
            for (Combattant* combattant : combattants) {
                if (combattant == nullptr || !combattant->EstVivant()) continue;
                const Vector2 cible = combattant->GetPosition();
                const float ex = cible.x - point.x;
                const float ey = cible.y - point.y;
                if (ex * ex + ey * ey <= 14.0f * 14.0f) {
                    combattant->RecevoirDegats(degats_, depart);
                    balle.active = false;
                    break;
                }
            }
            balle.position = point;
        }
    }
    balles_.erase(std::remove_if(balles_.begin(), balles_.end(),
        [](const Balle& balle) { return !balle.active; }), balles_.end());
}

void Mitraillette::Dessiner() const {
    for (const Balle& balle : balles_) {
        const float longueur = std::sqrt(balle.vitesse.x * balle.vitesse.x + balle.vitesse.y * balle.vitesse.y);
        if (longueur > 0.001f) {
            const Vector2 arriere{balle.position.x - balle.vitesse.x / longueur * 11.0f,
                                  balle.position.y - balle.vitesse.y / longueur * 11.0f};
            DrawLineEx(arriere, balle.position, 2.0f, Color{255, 205, 70, 145});
        }
        DrawCircleV(balle.position, 2.5f, YELLOW);
        DrawCircleV({balle.position.x - 1.0f, balle.position.y}, 1.0f, WHITE);
    }
}
