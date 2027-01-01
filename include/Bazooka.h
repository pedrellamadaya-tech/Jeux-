#pragma once
#include "Arme.h"
#include "Projectile.h"
#include "SystemeParticules.h"
#include <vector>
class Combattant;

class Bazooka final : public Arme {
public:
    Bazooka();
    void Tirer(Vector2 origine, Vector2 direction) override;
    void MettreAJour(float dt, CarteDestructible& carte) override;
    void MettreAJour(float dt, CarteDestructible& carte, const std::vector<Combattant*>& combattants);
    void Dessiner() const override;
private:
    std::vector<Projectile> projectiles_;
    SystemeParticules particules_;
    float vitesseProjectile_;
    float cadence_;
    float tempsAvantTir_;
    int rayonExplosion_;
    void Exploser(Vector2 position, CarteDestructible& carte,
                  const std::vector<Combattant*>& combattants);
};