#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include "Bullet.h"

class Player {
public:
    Player(const std::string &pngPath) : speed(8.5f), bulletSpeed(200.0f) { // Adjust bullet speed here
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
        bullets.emplace_back(sprite.getPosition().x + sprite.getGlobalBounds().width / 2 - bulletTexture.getSize().x / 2,
                             sprite.getPosition().y, 0.0f, -bulletSpeed, bulletTexture); // Use the bullet speed here
    }

    void update(float deltaTime) {
        for (auto it = bullets.begin(); it != bullets.end();) {
            it->update(deltaTime);
            if (it->isOffScreen()) {
                it = bullets.erase(it);
            } else {
                ++it;
            }
        }
    }

    void render(sf::RenderWindow &window) {
        window.draw(sprite);
        for (auto &bullet : bullets) {
            bullet.render(window);
        }
    }

    std::vector<Bullet> &getBullets() {
        return bullets;
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

    void move(const std::string &direction) {
        if (direction == "u" && sprite.getPosition().y > 0) {
            sprite.move(0, -speed);
        } else if (direction == "d" && sprite.getPosition().y < 780 - sprite.getGlobalBounds().height) {
            sprite.move(0, speed);
        } else if (direction == "l" && sprite.getPosition().x > 0) {
            sprite.move(-speed, 0);
        } else if (direction == "r" && sprite.getPosition().x < 800 - sprite.getGlobalBounds().width) {
            sprite.move(speed, 0);
        }
    }

private:
    sf::Texture tex;
    sf::Sprite sprite;
    float speed;
    float bulletSpeed; // Add a bullet speed member variable
    std::vector<Bullet> bullets;
    sf::Texture bulletTexture;
    sf::Clock clock;
};
