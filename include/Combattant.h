#pragma once
#include "raylib.h"

class Combattant {
public:
    Combattant(Vector2 position, float rayon, float pointsDeVie);
    virtual ~Combattant() = default;
    Combattant(const Combattant&) = delete;
    Combattant& operator=(const Combattant&) = delete;

    virtual void Dessiner() const = 0;
    void RecevoirDegats(float degats, Vector2 origineExplosion) noexcept;
    bool EstVivant() const noexcept;
    float GetPointsDeVie() const noexcept;
    Vector2 GetPosition() const noexcept;
    bool EstEnFlash() const noexcept;

protected:
    Vector2 position_;
    float rayon_;
    float pointsDeVie_;
    Vector2 impulsionCombat_;
    double finFlash_;
};