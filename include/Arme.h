#pragma once
#include "raylib.h"
class CarteDestructible;

class Arme {
public:
    Arme(float degats, float portee);
    virtual ~Arme() = default;
    Arme(const Arme&) = delete;
    Arme& operator=(const Arme&) = delete;
    virtual void Tirer(Vector2 origine, Vector2 direction) = 0;
    virtual void MettreAJour(float dt, CarteDestructible& carte) = 0;
    virtual void Dessiner() const = 0;
    float GetDegats() const noexcept;
    float GetPortee() const noexcept;
protected:
    float degats_;
    float portee_;
};
