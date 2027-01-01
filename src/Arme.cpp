#include "Arme.h"
Arme::Arme(float degats, float portee) : degats_(degats), portee_(portee) {}
float Arme::GetDegats() const noexcept { return degats_; }
float Arme::GetPortee() const noexcept { return portee_; }
