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

    // Player bullet going off top of screen
    bool isOffScreen() const {
        return sprite.getPosition().y + sprite.getGlobalBounds().height < 0;
    }

    // Enemy bullet going off bottom of screen
    bool isOffScreenDown() const {
        return sprite.getPosition().y > 820.0f;
    }

    sf::FloatRect getBounds() const {
        return sprite.getGlobalBounds();
    }

private:
    sf::Sprite sprite;
    sf::Vector2f velocity;
};