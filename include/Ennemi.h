#pragma once
#include "Combattant.h"
class CarteDestructible;

class Ennemi final : public Combattant {
public:
    explicit Ennemi(Vector2 positionInitiale);
    void MettreAJour(float deltaTime, const CarteDestructible& carte, Vector2 cible);
    void Dessiner() const override;
private:
    float vitesse_;
    float gravite_;
    bool auSol_;
    bool Collision(const CarteDestructible& carte, Vector2 centre) const;
};