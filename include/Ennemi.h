#pragma once
#include "Combattant.h"
#include <vector>
class CarteDestructible;

class Ennemi final : public Combattant {
public:
    explicit Ennemi(Vector2 positionInitiale);
    void MettreAJour(float deltaTime, const CarteDestructible& carte, Combattant& cible);
    void Dessiner() const override;
private:
    struct Tir {
        Vector2 position;
        Vector2 vitesse;
        float degats;
    };
    Vector2 vitesseMouvement_;
    float vitesse_;
    float gravite_;
    float delaiTir_;
    std::vector<Tir> tirs_;
    bool Collision(const CarteDestructible& carte, Vector2 centre) const;
    void TirerSur(Vector2 cible);
    void MettreAJourTirs(float dt, const CarteDestructible& carte, Combattant& cible);
};