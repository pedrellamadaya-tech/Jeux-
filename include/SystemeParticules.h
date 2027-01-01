#pragma once
#include "raylib.h"
#include <vector>

class SystemeParticules {
public:
    void CreerExplosion(Vector2 centre, int nombre, Color couleur);
    void MettreAJour(float dt);
    void Dessiner() const;
private:
    struct Particule {
        Vector2 position;
        Vector2 vitesse;
        float vie;
        float vieMax;
        float taille;
        Color couleur;
    };
    std::vector<Particule> particules_;
};
