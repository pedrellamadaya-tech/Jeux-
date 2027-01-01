#pragma once
#include "Combattant.h"
class CarteDestructible;

class Ver final : public Combattant {
public:
    explicit Ver(Vector2 positionInitiale);
    void MettreAJour(float deltaTime, const CarteDestructible& carte,
                     Camera2D camera, float directionMobile = 0.0f,
                     bool sautMobile = false, Vector2 viseeEcran = {0.0f, 0.0f},
                     bool viseeMobile = false);
    void Dessiner() const override;
    void AjouterVitesse(Vector2 impulsion) noexcept;
    Vector2 GetDirectionVisee() const noexcept;
private:
    Vector2 vitesse_;
    Vector2 impulsionExterne_;
    Vector2 directionVisee_;
    float vitesseDeplacement_;
    float puissanceSaut_;
    float gravite_;
    bool auSol_;
    bool sautMobilePrecedent_ = false;
    bool CollisionCercle(Vector2 centre, const CarteDestructible& carte) const;
    void DeplacerHorizontalement(float dt, const CarteDestructible& carte);
    void DeplacerVerticalement(float dt, const CarteDestructible& carte);
    void ActualiserVisee(Camera2D camera, Vector2 viseeEcran, bool viseeMobile);
};
