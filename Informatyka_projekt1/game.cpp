#include "game.h"
#include <iostream>
#include <optional>
#include <sstream>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
    m_pilka(320.f, 300.f, 4.f, 3.f, 8.f),
    m_klatka(0),
    m_koniecGry(false),
    m_punkty(0) {
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;

            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::update(sf::Time dt) {
    if (m_koniecGry) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    sf::FloatRect pilkaBounds({ m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius() },
        { 2 * m_pilka.getRadius(), 2 * m_pilka.getRadius() });
    for (size_t i = 0; i < m_bloki.size(); i++) {
        Stone& blok = m_bloki[i];

        sf::FloatRect blokBounds = blok.getGlobalBounds();
        std::optional<sf::FloatRect> czesc = pilkaBounds.findIntersection(blokBounds);
        if (!czesc) {
            continue;
        }

        float srodekX = blokBounds.position.x + blokBounds.size.x / 2;
        float srodekY = blokBounds.position.y + blokBounds.size.y / 2;
        bool odbicie = false;

        if (czesc->size.x < czesc->size.y) {
            if ((m_pilka.getX() < srodekX && m_pilka.getVx() > 0) ||
                (m_pilka.getX() > srodekX && m_pilka.getVx() < 0)) {
                m_pilka.bounceX();
                odbicie = true;
            }
        }
        else {
            if ((m_pilka.getY() < srodekY && m_pilka.getVy() > 0) ||
                (m_pilka.getY() > srodekY && m_pilka.getVy() < 0)) {
                m_pilka.bounceY();
                odbicie = true;
            }
        }

        if (odbicie) {
            blok.trafienie();
            m_punkty += 10;
            std::cout << "HIT STONE\n";
            if (blok.isDestroyed()) {
                m_bloki.erase(m_bloki.begin() + i);
            }
        }
        break;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_koniecGry = true;
        return;
    }

    m_klatka++;
    if (m_klatka % 10 == 0) {
        std::ostringstream linia;
        linia << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
            << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << "\n";
        std::cout << linia.str();
    }
}

void Game::render(sf::RenderTarget& target) {
    for (const Stone& blok : m_bloki) {
        blok.draw(target);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
}

bool Game::isGameOver() const {
    return m_koniecGry;
}

int Game::getPunkty() const {
    return m_punkty;
}