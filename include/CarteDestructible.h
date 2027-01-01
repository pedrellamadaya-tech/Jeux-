#pragma once
#include "raylib.h"
#include <cstddef>
#include <cstdint>
#include <vector>

class CarteDestructible {
public:
    CarteDestructible(int largeur, int hauteur);
    ~CarteDestructible();
    CarteDestructible(const CarteDestructible&) = delete;
    CarteDestructible& operator=(const CarteDestructible&) = delete;
    void Generer();
    bool EstSolide(int x, int y) const;
    void Creuser(int centreX, int centreY, int rayon);
    void Dessiner() const;
    int GetLargeur() const noexcept;
    int GetHauteur() const noexcept;
private:
    int largeur_;
    int hauteur_;
    std::vector<std::uint8_t> solide_;
    std::vector<Color> pixels_;
    Texture2D texture_{};
    bool EstDansCarte(int x, int y) const noexcept;
    std::size_t Index(int x, int y) const noexcept;
};
