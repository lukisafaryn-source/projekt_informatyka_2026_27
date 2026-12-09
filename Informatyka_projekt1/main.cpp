#include <iostream>
#include <sstream>
#include <optional>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({ (unsigned)WIDTH, (unsigned)HEIGHT }), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 300.f, 4.f, 3.f, 8.f);

    std::vector<Stone> bloki;

    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    int klatka = 0;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        sf::FloatRect pilkaBounds({ pilka.getX() - pilka.getRadius(), pilka.getY() - pilka.getRadius() },
            { 2 * pilka.getRadius(), 2 * pilka.getRadius() });
        for (Stone& blok : bloki) {
            if (blok.isDestroyed()) {
                continue;
            }

            sf::FloatRect blokBounds = blok.getGlobalBounds();
            std::optional<sf::FloatRect> czesc = pilkaBounds.findIntersection(blokBounds);
            if (!czesc) {
                continue;
            }

            float srodekX = blokBounds.position.x + blokBounds.size.x / 2;
            float srodekY = blokBounds.position.y + blokBounds.size.y / 2;
            bool odbicie = false;

            if (czesc->size.x < czesc->size.y) {
                if ((pilka.getX() < srodekX && pilka.getVx() > 0) ||
                    (pilka.getX() > srodekX && pilka.getVx() < 0)) {
                    pilka.bounceX();
                    odbicie = true;
                }
            }
            else {
                if ((pilka.getY() < srodekY && pilka.getVy() > 0) ||
                    (pilka.getY() > srodekY && pilka.getVy() < 0)) {
                    pilka.bounceY();
                    odbicie = true;
                }
            }

            if (odbicie) {
                blok.trafienie();
                std::cout << "HIT STONE\n";
            }
            break;
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
            break;
        }

        klatka++;
        if (klatka % 10 == 0) {
            std::ostringstream linia;
            linia << "x=" << pilka.getX() << " y=" << pilka.getY()
                << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << "\n";
            std::cout << linia.str();
        }

        window.clear(sf::Color(20, 20, 30));
        for (const Stone& blok : bloki) {
            blok.draw(window);
        }
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}