#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>

class Bullet {
public:
    Bullet(float x, float y, float xVel, float yVel, const sf::Texture &texture) 
        : velocity(xVel, yVel) {
        sprite.setTexture(texture);
        sprite.setPosition(x, y);
        sprite.setScale(0.5f, 0.5f);
    }

    void update(float deltaTime) {
        sprite.move(velocity * deltaTime);
    }

    void render(sf::RenderWindow &window) {
        window.draw(sprite);
    }

    bool isOffScreen() const {
        return sprite.getPosition().y + sprite.getGlobalBounds().height < 0;
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
};