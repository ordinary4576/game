#pragma once
#include "Enemy.h"

class Monster : public Enemy {
public:
    Monster(const std::string &pngPath, float hp) : Enemy(pngPath, hp, 4.0f) {}
};
