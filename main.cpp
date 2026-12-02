#include <iostream>
#include <string>
#include "pilka.h"

const int WIDTH = 640;
const int HEIGHT = 480;
const int KROKI = 100;

void symulacja(const std::string& tytul, Pilka p) {
    std::cout << "=== " << tytul << " ===\n";
    std::cout << "Start: x=" << p.getX() << ", y=" << p.getY()
        << ", vx=" << p.getVx() << ", vy=" << p.getVy()
        << ", radius=" << p.getRadius() << "\n";

    for (int krok = 1; krok <= KROKI; krok++) {
        p.przesun();
        std::string zdarzenie = p.kolizjaSciana(WIDTH, HEIGHT);

        std::cout << "Krok " << krok << ": x=" << p.getX()
            << ", y=" << p.getY()
            << ", vx=" << p.getVx()
            << ", vy=" << p.getVy()
            << zdarzenie << "\n";
    }
    std::cout << "\n";
}

int main() {
    const int r = 10;

    symulacja("Demonstracja A: lewa sciana (zmiana znaku vx)",
        Pilka(r + 1, 240, -4, 0, r));

    symulacja("Demonstracja B: dolna sciana (zmiana znaku vy)",
        Pilka(320, HEIGHT - r - 1, 0, 3, r));

    symulacja("Demonstracja C: odbicia pod katem (prawa sciana, potem dol)",
        Pilka(WIDTH - r - 1, 440, 5, 3, r));

    return 0;
}