#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>
#include <vector>
#include "Bullet.h"

class Enemy {
public:
    Enemy(const std::string &pngPath, float hp, float spd, float attackCd, float dmg)
        : health(hp), maxHealth(hp), speed(spd), attackCooldown(attackCd),
          attackTimer(0.0f), damage(dmg) {
        if (!tex.loadFromFile(pngPath)) {
            std::cerr << "Failed to load enemy texture: " << pngPath << std::endl;
        }
        sprite.setTexture(tex);
        sprite.setPosition(static_cast<float>(rand() % 700 + 50), static_cast<float>(rand() % 200));
        sprite.setScale(0.5f, 0.5f);

        // Load enemy bullet texture (red laser)
        if (!bulletTex.loadFromFile("img/enemy_laser.png")) {
            std::cerr << "Failed to load enemy bullet texture!" << std::endl;
        }
    }

    virtual ~Enemy() = default;

    virtual void update(float deltaTime) {
        sprite.move(0.0f, speed * deltaTime);

        // Fire periodically
        attackTimer += deltaTime;
        if (attackTimer >= attackCooldown) {
            attackTimer = 0.0f;
            fire();
        }

        // Update enemy bullets
        for (auto it = enemyBullets.begin(); it != enemyBullets.end(); ) {
            it->update(deltaTime);
            if (it->isOffScreenDown()) {
                it = enemyBullets.erase(it);
            } else {
                ++it;
            }
        }
    }

    virtual void render(sf::RenderWindow &window) {
        window.draw(sprite);

        // Draw health bar above enemy
        float barW = sprite.getGlobalBounds().width;
        float ratio = health / maxHealth;
        sf::RectangleShape bgBar(sf::Vector2f(barW, 5.f));
        bgBar.setFillColor(sf::Color(80, 0, 0));
        bgBar.setPosition(sprite.getPosition().x, sprite.getPosition().y - 8.f);
        window.draw(bgBar);

        sf::RectangleShape hpBar(sf::Vector2f(barW * ratio, 5.f));
        hpBar.setFillColor(sf::Color(220, 50, 50));
        hpBar.setPosition(sprite.getPosition().x, sprite.getPosition().y - 8.f);
        window.draw(hpBar);

        // Draw enemy bullets
        for (auto &b : enemyBullets) {
            b.render(window);
        }
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    void takeDamage(float dmg) {
        health -= dmg;
    }

    bool isDead() const {
        return health <= 0.0f;
    }

    float getDamage() const { return damage; }

    std::vector<Bullet> &getEnemyBullets() {
        return enemyBullets;
    }

    // Apply a difficulty multiplier to stats
    void applyDifficulty(float hpMult, float speedMult, float cooldownMult) {
        health *= hpMult;
        maxHealth = health;
        speed *= speedMult;
        attackCooldown *= cooldownMult;
    }

protected:
    sf::Texture tex;
    sf::Sprite sprite;
    float health;
    float maxHealth;
    float speed;
    float attackCooldown;
    float attackTimer;
    float damage;
    sf::Texture bulletTex;
    std::vector<Bullet> enemyBullets;

    void fire() {
        float bx = sprite.getPosition().x + sprite.getGlobalBounds().width / 2.0f - 5.0f;
        float by = sprite.getPosition().y + sprite.getGlobalBounds().height;
        enemyBullets.emplace_back(bx, by, 0.0f, 280.0f, bulletTex);
    }
};