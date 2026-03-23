#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "game.h"

class Menu {
public:
    Menu() { setupMenu(); }

    void displayMenu() {
        while (menuWindow.isOpen()) {
            handleEvents();
            render();
        }
    }

private:
    sf::RenderWindow menuWindow;
    sf::Font font;
    sf::Text titleText;
    sf::Text startText;
    sf::Text exitText;

    // Difficulty selection state
    bool choosingDiff = false;
    sf::Text diffTitle;
    sf::Text easyText;
    sf::Text normalText;
    sf::Text hardText;

    void setupMenu() {
        menuWindow.create(sf::VideoMode(800, 600), "Space Shooter");
        menuWindow.setFramerateLimit(60);

        if (!font.loadFromFile("fonts/Xolonium-Regular.ttf")) {
            std::cerr << "Failed to load font!" << std::endl;
            exit(1);
        }

        configureText(titleText,  "SPACE SHOOTER",         52, sf::Color::Cyan,   {130, 80});
        configureText(startText,  "Press ENTER to Start",  28, sf::Color::Green,  {230, 280});
        configureText(exitText,   "Press ESC to Exit",     28, sf::Color::Red,    {265, 340});

        // Difficulty screen texts
        configureText(diffTitle,  "Select Difficulty",     38, sf::Color::White,  {200, 150});
        configureText(easyText,   "1  -  Easy",            30, sf::Color(80,220,80),   {300, 270});
        configureText(normalText, "2  -  Normal",          30, sf::Color::Yellow,       {285, 330});
        configureText(hardText,   "3  -  Hard",            30, sf::Color(220,60,60),    {300, 390});
    }

    void configureText(sf::Text &text, const std::string &str, int size,
                       sf::Color color, sf::Vector2f pos) {
        text.setFont(font);
        text.setString(str);
        text.setCharacterSize(size);
        text.setFillColor(color);
        text.setPosition(pos);
    }

    void launchGame(Difficulty diff) {
        menuWindow.close();
        Game g(diff);
        g.startGame();
    }

    void handleEvents() {
        sf::Event e;
        while (menuWindow.pollEvent(e)) {
            if (e.type == sf::Event::Closed ||
               (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)) {
                if (choosingDiff)
                    choosingDiff = false; // back to main menu
                else
                    menuWindow.close();
            }
            if (e.type == sf::Event::KeyPressed) {
                if (!choosingDiff) {
                    if (e.key.code == sf::Keyboard::Enter)
                        choosingDiff = true;
                } else {
                    if (e.key.code == sf::Keyboard::Num1 || e.key.code == sf::Keyboard::Numpad1)
                        launchGame(Difficulty::EASY);
                    if (e.key.code == sf::Keyboard::Num2 || e.key.code == sf::Keyboard::Numpad2)
                        launchGame(Difficulty::NORMAL);
                    if (e.key.code == sf::Keyboard::Num3 || e.key.code == sf::Keyboard::Numpad3)
                        launchGame(Difficulty::HARD);
                }
            }
        }
    }

    void render() {
        menuWindow.clear(sf::Color::Black);
        if (!choosingDiff) {
            menuWindow.draw(titleText);
            menuWindow.draw(startText);
            menuWindow.draw(exitText);
        } else {
            menuWindow.draw(diffTitle);
            menuWindow.draw(easyText);
            menuWindow.draw(normalText);
            menuWindow.draw(hardText);
        }
        menuWindow.display();
    }
};

#endif // MENU_H