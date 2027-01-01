#pragma once
#include "raylib.h"

class Projectile {
public:
    Projectile(Vector2 position, Vector2 vitesse);
    void MettreAJour(float dt);
    void Dessiner() const;
    bool EstActif() const noexcept;
    void Desactiver() noexcept;
    Vector2 GetPosition() const noexcept;
private:
    Vector2 position_;
    Vector2 vitesse_;
    bool actif_;
};
