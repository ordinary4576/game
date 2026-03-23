#pragma once

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include "Player.h"
#include "Enemy.h"
#include "invaderr.h"
#include "Monster.h"
#include "Dragon.h"
#include "PowerUp.h"

enum class Difficulty { EASY, NORMAL, HARD };

class Game {
public:
    Game(Difficulty diff = Difficulty::NORMAL)
        : isPaused(false), powerUpActive(false), powerUpTimer(0.0f),
          enemySpawnTimer(0.0f), currentLevel(1), score(0),
          difficulty(diff), gameState(GameState::PLAYING),
          stateTimer(0.0f) {

        srand(static_cast<unsigned>(time(0)));
        player = new Player("img/player_ship.png");

        if (!bgTexture.loadFromFile("img/background.jpg"))
            std::cerr << "Failed to load background!" << std::endl;
        background.setTexture(bgTexture);
        background.setScale(1.f, 1.5f);

        if (!font.loadFromFile("fonts/Xolonium-Regular.ttf"))
            std::cerr << "Failed to load font!" << std::endl;

        setupHUD();
        spawnLevel(currentLevel);
    }

    ~Game() {
        delete player;
        for (auto e : enemies) delete e;
        delete powerUp;
    }

    void startGame() {
        sf::RenderWindow window(sf::VideoMode(800, 800), "Space Shooter");
        window.setFramerateLimit(60);

        while (window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();
            if (deltaTime > 0.05f) deltaTime = 0.05f; // cap delta

            handleEvents(window);

            if (gameState == GameState::PLAYING && !isPaused) {
                update(deltaTime);
            } else if (gameState == GameState::LEVEL_COMPLETE || 
                       gameState == GameState::GAME_OVER) {
                stateTimer += deltaTime;
                if (gameState == GameState::LEVEL_COMPLETE && stateTimer >= 2.5f) {
                    nextLevel();
                }
            }
            render(window);
        }
    }

private:
    enum class GameState { PLAYING, LEVEL_COMPLETE, GAME_OVER };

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
    float enemySpawnTimer;
    int currentLevel;
    int score;
    Difficulty difficulty;
    GameState gameState;
    float stateTimer;

    // HUD elements
    sf::Text scoreText;
    sf::Text levelText;
    sf::Text pauseText;
    sf::Text overlayText;
    sf::Text subOverlayText;
    sf::RectangleShape healthBarBg;
    sf::RectangleShape healthBar;
    sf::Text healthLabel;

    void setupHUD() {
        auto cfg = [&](sf::Text &t, int sz, sf::Color c, sf::Vector2f pos) {
            t.setFont(font); t.setCharacterSize(sz);
            t.setFillColor(c); t.setPosition(pos);
        };
        cfg(scoreText,  20, sf::Color::White,  {10, 10});
        cfg(levelText,  20, sf::Color::Yellow, {10, 35});
        cfg(healthLabel,18, sf::Color::White,  {10, 760});
        cfg(pauseText,  36, sf::Color::White,  {260, 380});
        pauseText.setString("PAUSED  (P to resume)");

        cfg(overlayText, 52, sf::Color::White, {0, 300});
        cfg(subOverlayText, 28, sf::Color(200,200,200), {0, 370});

        // Health bar background
        healthBarBg.setSize({200.f, 18.f});
        healthBarBg.setFillColor(sf::Color(80, 0, 0));
        healthBarBg.setPosition(100, 764);

        healthBar.setSize({200.f, 18.f});
        healthBar.setFillColor(sf::Color(50, 220, 50));
        healthBar.setPosition(100, 764);
    }

    // Difficulty multipliers
    void getDiffMults(float &hpM, float &spdM, float &cdM) {
        if (difficulty == Difficulty::EASY)   { hpM=0.7f; spdM=0.75f; cdM=1.6f; }
        else if (difficulty == Difficulty::HARD) { hpM=1.6f; spdM=1.35f; cdM=0.65f; }
        else                                  { hpM=1.0f; spdM=1.0f;  cdM=1.0f; }
    }

    void spawnLevel(int level) {
        for (auto e : enemies) delete e;
        enemies.clear();
        enemySpawnTimer = 0.0f;

        float hpM, spdM, cdM;
        getDiffMults(hpM, spdM, cdM);

        // Level 1: Invaders only
        // Level 2: Invaders + Monsters
        // Level 3: All types
        int invCount = 4 + (level - 1) * 2;
        int monCount = (level >= 2) ? 2 + (level - 2) * 2 : 0;
        int drgCount = (level >= 3) ? 2 : 0;

        for (int i = 0; i < invCount; i++) {
            auto *e = new Invader("img/enemy_" + std::to_string(1 + rand() % 3) + ".png", 50.f);
            e->applyDifficulty(hpM, spdM, cdM);
            enemies.push_back(e);
        }
        for (int i = 0; i < monCount; i++) {
            auto *e = new Monster("img/monster1.png", 80.f);
            e->applyDifficulty(hpM, spdM, cdM);
            enemies.push_back(e);
        }
        for (int i = 0; i < drgCount; i++) {
            auto *e = new Dragon("img/dragon1.png", 130.f);
            e->applyDifficulty(hpM, spdM, cdM);
            enemies.push_back(e);
        }
    }

    void nextLevel() {
        currentLevel++;
        stateTimer = 0.0f;
        if (currentLevel > 3) {
            // Victory!
            gameState = GameState::GAME_OVER; // reuse screen with win message
            overlayText.setString("  YOU WIN!");
            overlayText.setFillColor(sf::Color::Yellow);
            subOverlayText.setString("   Score: " + std::to_string(score) + "   Press ESC to quit");
        } else {
            gameState = GameState::PLAYING;
            player->resetHealth();
            spawnLevel(currentLevel);
        }
    }

    void triggerGameOver() {
        gameState = GameState::GAME_OVER;
        stateTimer = 0.0f;
        overlayText.setString("  GAME OVER");
        overlayText.setFillColor(sf::Color::Red);
        subOverlayText.setString("   Score: " + std::to_string(score) + "   Press ESC to quit");
    }

    void triggerLevelComplete() {
        gameState = GameState::LEVEL_COMPLETE;
        stateTimer = 0.0f;
        overlayText.setFillColor(sf::Color::Green);
        overlayText.setString("  LEVEL " + std::to_string(currentLevel) + " CLEAR!");
        subOverlayText.setString("   Next level in 2 seconds...");
    }

    void handleEvents(sf::RenderWindow &window) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();
                if (event.key.code == sf::Keyboard::P &&
                    gameState == GameState::PLAYING)
                    isPaused = !isPaused;
                if (gameState == GameState::PLAYING && !isPaused) {
                    if (event.key.code == sf::Keyboard::Up)    player->move("u");
                    if (event.key.code == sf::Keyboard::Down)  player->move("d");
                    if (event.key.code == sf::Keyboard::Left)  player->move("l");
                    if (event.key.code == sf::Keyboard::Right) player->move("r");
                    if (event.key.code == sf::Keyboard::Space) player->fire();
                }
            }
        }
    }

    void update(float deltaTime) {
        player->update(deltaTime);

        for (auto &enemy : enemies)
            enemy->update(deltaTime);

        if (powerUp) {
            powerUp->update(deltaTime);
            if (powerUpActive) {
                powerUpTimer += deltaTime;
                if (powerUpTimer >= 5.0f) { powerUpActive = false; powerUpTimer = 0.0f; }
            }
        }

        enemySpawnTimer += deltaTime;
        if (enemySpawnTimer >= 8.0f && enemies.size() < 12) {
            spawnWave();
            enemySpawnTimer = 0.0f;
        }

        checkCollisions();
        updateHUD();

        // Check if all enemies dead → level complete
        if (enemies.empty()) {
            triggerLevelComplete();
        }

        // Check player dead
        if (!player->isAlive()) {
            triggerGameOver();
        }
    }

    void spawnWave() {
        float hpM, spdM, cdM;
        getDiffMults(hpM, spdM, cdM);
        // Spawn a few extras mid-level
        auto *e = new Invader("img/enemy_" + std::to_string(1 + rand() % 3) + ".png", 50.f);
        e->applyDifficulty(hpM, spdM, cdM);
        enemies.push_back(e);
        if (currentLevel >= 2) {
            auto *m = new Monster("img/monster1.png", 80.f);
            m->applyDifficulty(hpM, spdM, cdM);
            enemies.push_back(m);
        }
    }

    void updateHUD() {
        scoreText.setString("Score: " + std::to_string(score));
        levelText.setString("Level: " + std::to_string(currentLevel) + "  [" +
            (difficulty == Difficulty::EASY ? "Easy" :
             difficulty == Difficulty::HARD ? "Hard" : "Normal") + "]");
        healthLabel.setString("HP");

        float ratio = static_cast<float>(player->getHealth()) / player->getMaxHealth();
        healthBar.setSize({200.f * ratio, 18.f});
        // Color shift: green -> yellow -> red
        if (ratio > 0.5f)
            healthBar.setFillColor(sf::Color(static_cast<sf::Uint8>((1.f-ratio)*2*255), 220, 50));
        else
            healthBar.setFillColor(sf::Color(220, static_cast<sf::Uint8>(ratio*2*220), 50));
    }

    void render(sf::RenderWindow &window) {
        window.clear(sf::Color::Black);
        window.draw(background);

        if (gameState == GameState::PLAYING || gameState == GameState::LEVEL_COMPLETE) {
            player->render(window);
            for (auto &enemy : enemies) enemy->render(window);
            if (powerUp) powerUp->render(window);

            // HUD
            window.draw(scoreText);
            window.draw(levelText);
            window.draw(healthLabel);
            window.draw(healthBarBg);
            window.draw(healthBar);

            if (isPaused) window.draw(pauseText);
        }

        if (gameState == GameState::LEVEL_COMPLETE || gameState == GameState::GAME_OVER) {
            // Draw a semi-transparent overlay
            sf::RectangleShape overlay({800.f, 800.f});
            overlay.setFillColor(sf::Color(0, 0, 0, 160));
            window.draw(overlay);
            window.draw(overlayText);
            window.draw(subOverlayText);
        }

        window.display();
    }

    void checkCollisions() {
        auto &bullets = player->getBullets();

        // Player bullets vs enemies
        for (auto bIt = bullets.begin(); bIt != bullets.end(); ) {
            bool removed = false;
            for (auto eIt = enemies.begin(); eIt != enemies.end(); ) {
                if (bIt->getBounds().intersects((*eIt)->getBounds())) {
                    (*eIt)->takeDamage(20.0f); // bullet deals 20 dmg
                    bIt = bullets.erase(bIt);
                    removed = true;
                    if ((*eIt)->isDead()) {
                        score += 100 + (currentLevel - 1) * 50;
                        delete *eIt;
                        eIt = enemies.erase(eIt);
                    }
                    break;
                } else {
                    ++eIt;
                }
            }
            if (!removed) ++bIt;
        }

        // Enemy bullets vs player
        for (auto &enemy : enemies) {
            auto &eBullets = enemy->getEnemyBullets();
            for (auto bIt = eBullets.begin(); bIt != eBullets.end(); ) {
                if (player->isAlive() && bIt->getBounds().intersects(player->getBounds())) {
                    player->takeDamage(static_cast<int>(enemy->getDamage()));
                    bIt = eBullets.erase(bIt);
                } else {
                    ++bIt;
                }
            }
        }

        // Enemy body collision with player (ramming)
        for (auto &enemy : enemies) {
            if (player->isAlive() && enemy->getBounds().intersects(player->getBounds())) {
                player->takeDamage(5);
            }
        }

        // Enemy moves off bottom → remove (has passed player)
        for (auto eIt = enemies.begin(); eIt != enemies.end(); ) {
            if ((*eIt)->getBounds().top > 820.f) {
                delete *eIt;
                eIt = enemies.erase(eIt);
            } else {
                ++eIt;
            }
        }

        // Power-up collision
        if (powerUp && player->isAlive() &&
            player->getBounds().intersects(powerUp->getBounds())) {
            powerUpActive = true; powerUpTimer = 0.0f;
            delete powerUp; powerUp = nullptr;
        }
    }
};
