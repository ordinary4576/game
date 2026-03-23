#pragma once

#include "Enemy.h"

class Invader : public Enemy {
public:
    Invader(const std::string &pngPath, float hp) : Enemy(pngPath, hp, 3.0f) {}
};