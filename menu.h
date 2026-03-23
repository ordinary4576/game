#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <iostream>
#include "game.h"

class Menu {
public:
    Menu() {
        setupMenu();
    }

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

    void setupMenu() {
        menuWindow.create(sf::VideoMode(800, 600), "Main Menu");
        if (!font.loadFromFile("fonts/Xolonium-Regular.ttf")) {
            std::cerr << "Failed to load font!" << std::endl;
            exit(1);
        }
        configureText(titleText, "Space Shooter", 50, sf::Color::White, {200, 100});
        configureText(startText, "Press Enter to Start", 30, sf::Color::Green, {250, 300});
        configureText(exitText, "Press Esc to Exit", 30, sf::Color::Red, {250, 400});
    }

    void configureText(sf::Text &text, const std::string &str, int size, sf::Color color, sf::Vector2f pos) {
        text.setFont(font);
        text.setString(str);
        text.setCharacterSize(size);
        text.setFillColor(color);
        text.setPosition(pos);
    }

    void handleEvents() {
        sf::Event e;
        while (menuWindow.pollEvent(e)) {
            if (e.type == sf::Event::Closed || (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape))
                menuWindow.close();
            if (e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Enter) {
                menuWindow.close();
                Game g;
                g.startGame();
            }
        }
    }

    void render() {
        menuWindow.clear(sf::Color::Black);
        menuWindow.draw(titleText);
        menuWindow.draw(startText);
        menuWindow.draw(exitText);
        menuWindow.display();
    }
};

#endif // MENU_H