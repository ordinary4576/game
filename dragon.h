#pragma once
#include "Enemy.h"

class Dragon : public Enemy {
public:
    Dragon(const std::string &pngPath, float hp) : Enemy(pngPath, hp, 6.0f) {}
};
