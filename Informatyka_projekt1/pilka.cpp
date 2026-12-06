#include "pilka.h"
#include "paletka.h"
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : x(startX), y(startY), vx(startVx), vy(startVy), radius(r) {
    shape.setRadius(radius);
    shape.setOrigin({ radius, radius });
    shape.setPosition({ x, y });
    shape.setFillColor(sf::Color::White);
}

void Pilka::move() {
    x += vx;
    y += vy;
    shape.setPosition({ x, y });
}

void Pilka::bounceX() { vx = -vx; }

void Pilka::bounceY() { vy = -vy; }

void Pilka::collideWalls(float width, float height) {
    if (x - radius <= 0) {
        bounceX();
        x = radius;
    }
    else if (x + radius >= width) {
        bounceX();
        x = width - radius;
    }

    if (y - radius <= 0) {
        bounceY();
        y = radius;
    }

    shape.setPosition({ x, y });
}

bool Pilka::collidePaddle(const Paletka& p) {
    float lewo = p.getX() - p.getSzerokosc() / 2;
    float prawo = p.getX() + p.getSzerokosc() / 2;
    float gora = p.getY() - p.getWysokosc() / 2;

    if (x >= lewo && x <= prawo && y + radius >= gora && y - radius < gora) {
        vy = -std::abs(vy);
        y = gora - radius;
        shape.setPosition({ x, y });
        return true;
    }

    return false;
}

void Pilka::draw(sf::RenderTarget& target) {
    target.draw(shape);
}

float Pilka::getX() const { return x; }
float Pilka::getY() const { return y; }
float Pilka::getVx() const { return vx; }
float Pilka::getVy() const { return vy; }
float Pilka::getRadius() const { return radius; }