#pragma once
#include "Arme.h"
#include <vector>
class Combattant;

class Mitraillette final : public Arme {
public:
    Mitraillette();
    void Tirer(Vector2 origine, Vector2 direction) override;
    void MettreAJour(float dt, CarteDestructible& carte) override;
    void MettreAJour(float dt, CarteDestructible& carte,
                     const std::vector<Combattant*>& combattants);
    void Dessiner() const override;
private:
    struct Balle {
        Vector2 position;
        Vector2 vitesse;
        float distanceParcourue;
        bool active;
    };
    std::vector<Balle> balles_;
    float cadence_;
    float tempsAvantTir_;
};