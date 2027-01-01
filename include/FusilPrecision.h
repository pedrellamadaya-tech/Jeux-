#pragma once
#include "Arme.h"
#include <vector>
class Combattant;

class FusilPrecision final : public Arme {
public:
    FusilPrecision();
    void Tirer(Vector2 origine, Vector2 direction) override;
    void MettreAJour(float dt, CarteDestructible& carte) override;
    void MettreAJour(float dt, CarteDestructible& carte,
                     const std::vector<Combattant*>& combattants);
    void Dessiner() const override;
private:
    struct Tir { Vector2 position; Vector2 vitesse; float parcourue; bool actif; };
    std::vector<Tir> tirs_;
    float delai_;
};