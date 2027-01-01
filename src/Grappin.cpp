#include "Grappin.h"
#include "CarteDestructible.h"
#include "Ver.h"
#include <algorithm>
#include <cmath>

Grappin::Grappin()
    : ancrage_{0.0f, 0.0f}, longueurCorde_(0.0f),
      porteeMaximale_(620.0f), accelerationTraction_(1150.0f),
      accroche_(false) {}

void Grappin::Accrocher(Vector2 origine, Vector2 direction,
                        const CarteDestructible& carte) {
    constexpr float PAS_RAYON = 4.0f;
    for (float distance = 18.0f; distance <= porteeMaximale_; distance += PAS_RAYON) {
        const Vector2 point{origine.x + direction.x * distance,
                            origine.y + direction.y * distance};
        const int x = static_cast<int>(std::round(point.x));
        const int y = static_cast<int>(std::round(point.y));
        if (x < 0 || x >= carte.GetLargeur() ||
            y < 0 || y >= carte.GetHauteur()) return;
        if (!carte.EstSolide(x, y)) continue;
        ancrage_ = point;
        longueurCorde_ = std::max(55.0f, distance - 12.0f);
        accroche_ = true;
        return;
    }
}

void Grappin::Detacher() noexcept {
    accroche_ = false;
    longueurCorde_ = 0.0f;
}

void Grappin::AppliquerTraction(float dt, Ver& ver) const {
    if (!accroche_) return;
    const Vector2 position = ver.GetPosition();
    const Vector2 delta{ancrage_.x - position.x, ancrage_.y - position.y};
    const float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (distance <= longueurCorde_ || distance <= 0.001f) return;
    const float extension = distance - longueurCorde_;
    const float intensite = std::min(accelerationTraction_ * dt,
                                     extension * 8.0f * dt);
    ver.AjouterVitesse({(delta.x / distance) * intensite,
                        (delta.y / distance) * intensite});
}

void Grappin::MettreAJour(float dt, Ver& ver, const CarteDestructible& carte,
                          bool toucheMobile) {
    const bool sourisPresse = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);
    const bool sourisRelache = IsMouseButtonReleased(MOUSE_BUTTON_RIGHT);
    const bool mobilePresse = toucheMobile && !toucheMobilePrecedente_;
    const bool mobileRelache = !toucheMobile && toucheMobilePrecedente_;
    if (sourisPresse || mobilePresse) {
        Detacher();
        Accrocher(ver.GetPosition(), ver.GetDirectionVisee(), carte);
    }
    if (sourisRelache || mobileRelache) Detacher();
    toucheMobilePrecedente_ = toucheMobile;
    AppliquerTraction(dt, ver);
}

void Grappin::Dessiner(Vector2 positionVer) const {
    if (!accroche_) return;
    DrawLineEx(positionVer, ancrage_, 2.5f, Color{225, 220, 190, 255});
    DrawCircleV(ancrage_, 5.0f, ORANGE);
}
bool Grappin::EstAccroche() const noexcept { return accroche_; }
