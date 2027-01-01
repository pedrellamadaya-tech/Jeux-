#pragma once
#include "raylib.h"
class CarteDestructible;

class Ver {
public:
    explicit Ver(Vector2 positionInitiale);
    void MettreAJour(float deltaTime, const CarteDestructible& carte);
    void Dessiner() const;
    void AjouterVitesse(Vector2 impulsion) noexcept;
    Vector2 GetPosition() const noexcept;
    Vector2 GetDirectionVisee() const noexcept;
private:
    Vector2 position_;
    Vector2 vitesse_;
    Vector2 impulsionExterne_;
    Vector2 directionVisee_;
    float rayon_;
    float vitesseDeplacement_;
    float puissanceSaut_;
    float gravite_;
    bool auSol_;
    bool CollisionCercle(Vector2 centre, const CarteDestructible& carte) const;
    void DeplacerHorizontalement(float dt, const CarteDestructible& carte);
    void DeplacerVerticalement(float dt, const CarteDestructible& carte);
    void ActualiserVisee();
};
