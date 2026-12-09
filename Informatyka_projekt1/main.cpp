#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <string>
#include <vector>
#include "game.h"
#include "menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({ (unsigned)WIDTH, (unsigned)HEIGHT }), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cout << "Nie udalo sie wczytac czcionki\n";
    }
    std::vector<int> wyniki;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        currentState = GameState::Playing;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        currentState = GameState::Scores;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        currentState = GameState::Exiting;
                    }
                }
                else if (currentState == GameState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        currentState = GameState::Menu;
                    }
                }
                else if (currentState == GameState::Scores) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                        keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Exiting) {
            window.close();
            break;
        }

        sf::Time dt = deltaClock.restart();

        if (currentState == GameState::Playing) {
            game.update(dt);
            if (game.isGameOver()) {
                wyniki.push_back(game.getPunkty());
                game = Game();
                currentState = GameState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu) {
            menu.draw(window);
        }
        else if (currentState == GameState::Playing) {
            game.render(window);

            sf::Text punkty(font, "Punkty: " + std::to_string(game.getPunkty()), 20);
            punkty.setPosition({ 10.f, 10.f });
            window.draw(punkty);
        }
        else if (currentState == GameState::Scores) {
            std::string napis = "OSTATNIE WYNIKI\n\n";
            if (wyniki.empty()) {
                napis += "Brak wynikow\n";
            }
            for (int i = (int)wyniki.size() - 1, nr = 1; i >= 0 && nr <= 10; i--, nr++) {
                napis += std::to_string(nr) + ". " + std::to_string(wyniki[i]) + " pkt\n";
            }
            napis += "\nESC - powrot do menu";

            sf::Text tekst(font, napis, 28);
            tekst.setPosition({ 50.f, 30.f });
            window.draw(tekst);
        }
        window.display();
    }

    return 0;
}