#include "SystemeParticules.h"
#include <algorithm>
#include <cmath>

void SystemeParticules::CreerExplosion(Vector2 centre, int nombre, Color couleur) {
    for (int i = 0; i < nombre; ++i) {
        const float angle = static_cast<float>(GetRandomValue(0, 359)) * DEG2RAD;
        const float vitesse = static_cast<float>(GetRandomValue(65, 260));
        const float vie = static_cast<float>(GetRandomValue(25, 65)) / 100.0f;
        particules_.push_back({
            centre,
            {std::cos(angle) * vitesse, std::sin(angle) * vitesse},
            vie, vie,
            static_cast<float>(GetRandomValue(2, 5)),
            couleur
        });
    }
}

void SystemeParticules::MettreAJour(float dt) {
    for (Particule& p : particules_) {
        p.vie -= dt;
        p.vitesse.y += 360.0f * dt;
        p.position.x += p.vitesse.x * dt;
        p.position.y += p.vitesse.y * dt;
    }
    particules_.erase(std::remove_if(particules_.begin(), particules_.end(),
        [](const Particule& p) { return p.vie <= 0.0f; }), particules_.end());
}

void SystemeParticules::Dessiner() const {
    for (const Particule& p : particules_) {
        const float ratio = p.vie / p.vieMax;
        Color couleur = p.couleur;
        couleur.a = static_cast<unsigned char>(255.0f * ratio);
        DrawCircleV(p.position, std::max(0.5f, p.taille * ratio), couleur);
    }
}
