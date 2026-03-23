#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class Enemy {
public:
    Enemy(const std::string &pngPath, float hp, float spd) : health(hp), speed(spd) {
        if (!tex.loadFromFile(pngPath)) {
            std::cerr << "Failed to load enemy texture!" << std::endl;
        }
        sprite.setTexture(tex);
        sprite.setPosition(rand() % 800, rand() % 400);
        sprite.setScale(0.5f, 0.5f);
    }

    virtual ~Enemy() = default;

    virtual void update(float deltaTime) {
        sprite.move(0.0f, speed * deltaTime);
    }

    virtual void render(sf::RenderWindow &window) {
        window.draw(sprite);
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

protected:
    sf::Texture tex;
    sf::Sprite sprite;
    float health;
    float speed;
};