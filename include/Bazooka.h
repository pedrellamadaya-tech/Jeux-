#pragma once
#include "Arme.h"
#include "Projectile.h"
#include <vector>

class Bazooka final : public Arme {
public:
    Bazooka();
    void Tirer(Vector2 origine, Vector2 direction) override;
    void MettreAJour(float dt, CarteDestructible& carte) override;
    void Dessiner() const override;
private:
    std::vector<Projectile> projectiles_;
    float vitesseProjectile_;
    int rayonExplosion_;
    void Exploser(Vector2 position, CarteDestructible& carte);
};
