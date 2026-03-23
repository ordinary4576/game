#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Bullet.h"

class Player {
public:
    Player(const std::string &pngPath)
        : speed(8.5f), bulletSpeed(400.0f), health(100), maxHealth(100), alive(true) {
        if (!tex.loadFromFile(pngPath)) {
            std::cerr << "Failed to load player texture!" << std::endl;
        }
        sprite.setTexture(tex);
        sprite.setPosition(340, 700);
        sprite.setScale(0.75f, 0.75f);

        if (!bulletTexture.loadFromFile("img/PNG/Lasers/laserBlue02.png")) {
            std::cerr << "Failed to load bullet texture!" << std::endl;
        }
    }

    void fire() {
        if (!alive) return;
        float bx = sprite.getPosition().x + sprite.getGlobalBounds().width / 2.0f
                   - bulletTexture.getSize().x * 0.25f;
        float by = sprite.getPosition().y;
        bullets.emplace_back(bx, by, 0.0f, -bulletSpeed, bulletTexture);
    }

    void update(float deltaTime) {
        if (!alive) return;
        for (auto it = bullets.begin(); it != bullets.end(); ) {
            it->update(deltaTime);
            if (it->isOffScreen()) {
                it = bullets.erase(it);
            } else {
                ++it;
            }
        }
    }

    void render(sf::RenderWindow &window) {
        if (!alive) return;
        window.draw(sprite);
        for (auto &bullet : bullets) {
            bullet.render(window);
        }
    }

    std::vector<Bullet> &getBullets() { return bullets; }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }

    void move(const std::string &direction) {
        if (!alive) return;
        if (direction == "u" && sprite.getPosition().y > 0)
            sprite.move(0, -speed);
        else if (direction == "d" && sprite.getPosition().y < 780 - sprite.getGlobalBounds().height)
            sprite.move(0, speed);
        else if (direction == "l" && sprite.getPosition().x > 0)
            sprite.move(-speed, 0);
        else if (direction == "r" && sprite.getPosition().x < 800 - sprite.getGlobalBounds().width)
            sprite.move(speed, 0);
    }

    void takeDamage(int dmg) {
        if (!alive) return;
        health -= dmg;
        if (health <= 0) {
            health = 0;
            alive = false;
        }
    }

    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isAlive() const { return alive; }
    void resetHealth() { health = maxHealth; alive = true; sprite.setPosition(340, 700); }
    sf::Vector2f getPosition() const { return sprite.getPosition(); }

private:
    sf::Texture tex;
    sf::Sprite sprite;
    float speed;
    float bulletSpeed;
    std::vector<Bullet> bullets;
    sf::Texture bulletTexture;
    int health;
    int maxHealth;
    bool alive;
};
