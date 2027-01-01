#pragma once
#include "raylib.h"

class CarteDestructible;
class Ver;

class Grappin {
public:
    Grappin();
    void MettreAJour(float deltaTime, Ver& ver, const CarteDestructible& carte,
                     bool toucheMobile = false);
    void Dessiner(Vector2 positionVer) const;
    bool EstAccroche() const noexcept;
private:
    Vector2 ancrage_;
    float longueurCorde_;
    float porteeMaximale_;
    float accelerationTraction_;
    bool accroche_;
    bool toucheMobilePrecedente_ = false;
    void Accrocher(Vector2 origine, Vector2 direction,
                   const CarteDestructible& carte);
    void Detacher() noexcept;
    void AppliquerTraction(float deltaTime, Ver& ver) const;
};
