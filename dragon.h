#pragma once
#include "Enemy.h"

// Dragon: fast, high HP, fast fire rate, zigzag movement
class Dragon : public Enemy {
public:
    Dragon(const std::string &pngPath, float hp)
        : Enemy(pngPath, hp, 60.0f, 1.2f, 25.0f),
          zigzagTimer(0.0f), zigzagDir(1.0f) {}

    void update(float deltaTime) override {
        // Zigzag horizontally
        zigzagTimer += deltaTime;
        if (zigzagTimer >= 0.8f) {
            zigzagDir *= -1.0f;
            zigzagTimer = 0.0f;
        }
        sprite.move(zigzagDir * 80.0f * deltaTime, speed * deltaTime);

        // Keep within screen bounds
        float x = sprite.getPosition().x;
        if (x < 0) { sprite.setPosition(0, sprite.getPosition().y); zigzagDir = 1.0f; }
        if (x + sprite.getGlobalBounds().width > 800) {
            sprite.setPosition(800 - sprite.getGlobalBounds().width, sprite.getPosition().y);
            zigzagDir = -1.0f;
        }

        // Attack timer & enemy bullet update
        attackTimer += deltaTime;
        if (attackTimer >= attackCooldown) {
            attackTimer = 0.0f;
            fire();
        }
        for (auto it = enemyBullets.begin(); it != enemyBullets.end(); ) {
            it->update(deltaTime);
            if (it->isOffScreenDown()) it = enemyBullets.erase(it);
            else ++it;
        }
    }

private:
    float zigzagTimer;
    float zigzagDir;
};
