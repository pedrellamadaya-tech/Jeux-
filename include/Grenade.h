#pragma once
#include "Arme.h"
#include "SystemeParticules.h"
#include <vector>
class Combattant;

class Grenade final : public Arme {
public:
    Grenade();
    void Tirer(Vector2 origine, Vector2 direction) override;
    void MettreAJour(float dt, CarteDestructible& carte) override;
    void MettreAJour(float dt, CarteDestructible& carte,
                     const std::vector<Combattant*>& combattants);
    void Dessiner() const override;
private:
    struct Bombe { Vector2 position; Vector2 vitesse; float fusee; bool active; };
    struct Effet { Vector2 position; float tempsRestant; };
    std::vector<Bombe> bombes_;
    std::vector<Effet> effets_;
    SystemeParticules particules_;
    float delai_;
    void Exploser(const Vector2& position, CarteDestructible& carte,
                  const std::vector<Combattant*>& combattants);
};
