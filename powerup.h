#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <iostream>

class PowerUp {
public:
    PowerUp(float x, float y, float spd, const std::string &pngPath) 
        : xVelocity(0.0f), yVelocity(spd) {
        if (!tex.loadFromFile(pngPath)) {
            std::cerr << "Failed to load power-up texture!" << std::endl;
        }
        sprite.setTexture(tex);
        sprite.setPosition(x, y);
        sprite.setScale(0.5f, 0.5f);
    }

    void update(float deltaTime) {
        sprite.move(xVelocity * deltaTime, yVelocity * deltaTime);
    }

    void render(sf::RenderWindow &window) {
        window.draw(sprite);
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

private:
    sf::Texture tex;
    sf::Sprite sprite;
    float xVelocity;
    float yVelocity;
};