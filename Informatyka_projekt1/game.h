#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_klatka;
    bool m_koniecGry;
    int m_punkty;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const;
    int getPunkty() const;
};;