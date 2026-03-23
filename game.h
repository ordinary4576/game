#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Enemy.h"
#include "invaderr.h"
#include "Monster.h"
#include "Dragon.h"
#include "PowerUp.h"

class Game {
public:
    Game() : isPaused(false), powerUpActive(false), powerUpTimer(0.0f), enemySpawnTimer(0.0f) {
        player = new Player("img/player_ship.png");
        if (!bgTexture.loadFromFile("img/background.jpg")) {
            std::cerr << "Failed to load background texture!" << std::endl;
        }
        background.setTexture(bgTexture);
        background.setScale(1, 1.5);
        if (!font.loadFromFile("fonts/Xolonium-Regular.ttf")) {
            std::cerr << "Failed to load font!" << std::endl;
        }
        pauseText.setFont(font);
        pauseText.setString("Game Paused");
        pauseText.setCharacterSize(24);
        pauseText.setFillColor(sf::Color::White);
        pauseText.setPosition(300, 350);

        // Initial spawn of enemies
        spawnEnemies();
    }

    void startGame() {
        srand(static_cast<unsigned>(time(0)));
        sf::RenderWindow window(sf::VideoMode(800, 800), "Space Shooter");

        while (window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();
            handleEvents(window);
            if (!isPaused) {
                update(deltaTime);
            }
            render(window);
        }
    }

private:
    sf::Sprite background;
    sf::Texture bgTexture;
    Player *player;
    sf::Clock clock;
    std::vector<Enemy *> enemies;
    PowerUp *powerUp = nullptr;
    bool isPaused;
    bool powerUpActive;
    float powerUpTimer;
    sf::Font font;
    sf::Text pauseText;
    float enemySpawnTimer;

    void handleEvents(sf::RenderWindow &window) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::P)
                isPaused = !isPaused;
            if (event.key.code == sf::Keyboard::Up)
                player->move("u");
            if (event.key.code == sf::Keyboard::Down)
                player->move("d");
            if (event.key.code == sf::Keyboard::Left)
                player->move("l");
            if (event.key.code == sf::Keyboard::Right)
                player->move("r");
            if (event.key.code == sf::Keyboard::Space)
                player->fire();
        }
    }
}


    void update(float deltaTime) {
        player->update(deltaTime);

        // Update each enemy
        for (auto &enemy : enemies) {
            enemy->update(deltaTime);
        }

        // Update power-up if it exists
        if (powerUp) {
            powerUp->update(deltaTime);
            if (powerUpActive) {
                powerUpTimer += deltaTime;
                if (powerUpTimer >= 5.0f) {
                    powerUpActive = false;
                    powerUpTimer = 0.0f;
                }
            }
        }

        // Spawn new enemies periodically
        enemySpawnTimer += deltaTime;
        if (enemySpawnTimer >= 3.0f) { // Spawn enemies every 3 seconds
            spawnEnemies();
            enemySpawnTimer = 0.0f;
        }

        checkCollisions();
    }

    void render(sf::RenderWindow &window) {
        window.clear(sf::Color::Black);
        window.draw(background);
        player->render(window);

        // Render each enemy
        for (auto &enemy : enemies) {
            enemy->render(window);
        }

        // Render power-up if it exists
        if (powerUp) {
            powerUp->render(window);
        }

        // Render pause text if the game is paused
        if (isPaused) {
            window.draw(pauseText);
        }

        window.display();
    }

    void spawnEnemies() {
        enemies.push_back(new Invader("img/enemy_3.png", 50));
        enemies.push_back(new Monster("img/monster1.png", 30));
        enemies.push_back(new Dragon("img/dragon1.png", 20));
    }

    void spawnPowerUp() {
        float x = static_cast<float>(rand() % 780);
        float y = -50.0f; // Spawn above the screen
        powerUp = new PowerUp(x, y, 100, "img/powerup.png");
    }

    void checkCollisions() {
        auto &bullets = player->getBullets();
        for (auto bulletIt = bullets.begin(); bulletIt != bullets.end();) {
            bool bulletRemoved = false;
            for (auto enemyIt = enemies.begin(); enemyIt != enemies.end();) {
                if (bulletIt->getBounds().intersects((*enemyIt)->getBounds())) {
                    delete *enemyIt;
                    enemyIt = enemies.erase(enemyIt);
                    bulletIt = bullets.erase(bulletIt);
                    bulletRemoved = true;
                    break; // Break the enemy loop and move to the next bullet
                } else {
                    ++enemyIt;
                }
            }
            if (!bulletRemoved) {
                ++bulletIt;
            }
        }

        // Check collision between player and power-up
        if (powerUp && player->getBounds().intersects(powerUp->getBounds())) {
            powerUpActive = true;
            powerUpTimer = 0.0f;
            delete powerUp;
            powerUp = nullptr;
            spawnPowerUp();
        }
    }
};
