#pragma once
#include "Enemy.h"

// Monster: medium speed, medium HP, medium fire rate
class Monster : public Enemy {
public:
    Monster(const std::string &pngPath, float hp)
        : Enemy(pngPath, hp, 50.0f, 2.0f, 15.0f) {}
};
