#include "paletka.h"
#include <algorithm>

Paletka::Paletka(float startX, float startY, float szer, float wys, float pred)
    : x(startX), y(startY), szerokosc(szer), wysokosc(wys), predkosc(pred) {
    shape.setSize({ szerokosc, wysokosc });
    shape.setOrigin({ szerokosc / 2, wysokosc / 2 });
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color::Green);
}

void Paletka::moveLeft() {
    x -= predkosc;
    shape.setPosition({ x, y });
}

void Paletka::moveRight() {
    x += predkosc;
    shape.setPosition({ x, y });
}

void Paletka::clampToBounds(float width) {
    x = std::clamp(x, szerokosc / 2, width - szerokosc / 2);
    shape.setPosition({ x, y });
}

void Paletka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Paletka::getX() const { return x; }
float Paletka::getY() const { return y; }
float Paletka::getSzerokosc() const { return szerokosc; }
float Paletka::getWysokosc() const { return wysokosc; }