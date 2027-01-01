#include "CarteDestructible.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
std::size_t CalculerTaille(int largeur, int hauteur) {
    if (largeur <= 0 || hauteur <= 0) {
        throw std::invalid_argument("Dimensions de carte invalides.");
    }
    return static_cast<std::size_t>(largeur) * static_cast<std::size_t>(hauteur);
}

constexpr Color TERRE{112, 77, 49, 255};
constexpr Color AIR{0, 0, 0, 0};
}

CarteDestructible::CarteDestructible(int largeur, int hauteur)
    : largeur_(largeur), hauteur_(hauteur),
      solide_(CalculerTaille(largeur, hauteur), 0),
      pixels_(CalculerTaille(largeur, hauteur), AIR) {
    Generer();
}

CarteDestructible::~CarteDestructible() {
    if (texture_.id != 0) UnloadTexture(texture_);
}

bool CarteDestructible::EstDansCarte(int x, int y) const noexcept {
    return x >= 0 && x < largeur_ && y >= 0 && y < hauteur_;
}

std::size_t CarteDestructible::Index(int x, int y) const noexcept {
    return static_cast<std::size_t>(y) * static_cast<std::size_t>(largeur_)
         + static_cast<std::size_t>(x);
}

void CarteDestructible::Generer() {
    for (int x = 0; x < largeur_; ++x) {
        const float xf = static_cast<float>(x);
        const float surface = static_cast<float>(hauteur_) * 0.55f
            + std::sin(xf * 0.012f) * 34.0f
            + std::sin(xf * 0.031f) * 13.0f
            + std::sin(xf * 0.071f) * 5.0f;
        const int debut = std::clamp(static_cast<int>(surface), 0, hauteur_);
        for (int y = debut; y < hauteur_; ++y) {
            const std::size_t i = Index(x, y);
            solide_[i] = 1;
            pixels_[i] = TERRE;
        }
    }

    Image image = GenImageColor(largeur_, hauteur_, BLANK);
    if (image.data == nullptr) {
        throw std::runtime_error("Creation de l'image du terrain impossible.");
    }
    std::copy(pixels_.begin(), pixels_.end(), static_cast<Color*>(image.data));
    texture_ = LoadTextureFromImage(image);
    UnloadImage(image);
    if (texture_.id == 0) {
        throw std::runtime_error("Chargement de la texture du terrain impossible.");
    }
    SetTextureFilter(texture_, TEXTURE_FILTER_POINT);
}

bool CarteDestructible::EstSolide(int x, int y) const {
    if (x < 0 || x >= largeur_ || y >= hauteur_) return true;
    if (y < 0) return false;
    return solide_[Index(x, y)] != 0;
}

void CarteDestructible::Creuser(int cx, int cy, int rayon) {
    if (rayon <= 0) return;
    const int r2 = rayon * rayon;
    const int minX = std::max(0, cx - rayon);
    const int maxX = std::min(largeur_ - 1, cx + rayon);
    const int minY = std::max(0, cy - rayon);
    const int maxY = std::min(hauteur_ - 1, cy + rayon);

    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            const int dx = x - cx;
            const int dy = y - cy;
            if (dx * dx + dy * dy > r2) continue;
            const std::size_t i = Index(x, y);
            solide_[i] = 0;
            pixels_[i] = AIR;
        }
    }
    UpdateTexture(texture_, pixels_.data());
}

void CarteDestructible::Dessiner() const {
    DrawTexture(texture_, 0, 0, WHITE);
}
int CarteDestructible::GetLargeur() const noexcept { return largeur_; }
int CarteDestructible::GetHauteur() const noexcept { return hauteur_; }
