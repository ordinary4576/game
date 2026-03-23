#pragma once
#include "Enemy.h"

// Invader: basic enemy, slow, low HP, low damage
class Invader : public Enemy {
public:
    Invader(const std::string &pngPath, float hp)
        : Enemy(pngPath, hp, 30.0f, 3.0f, 8.0f) {}
};