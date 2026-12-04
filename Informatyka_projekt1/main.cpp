#include <iostream>
#include <string>
#include "pilka.h"
#include "paletka.h"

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

void symulacjaPaletki() {
    std::cout << "=== Ruch paletki ===\n";

    Paletka pal(320, 450, 80, 10);

    for (int krok = 1; krok <= KROKI; krok++) {
        if (krok % 90 < 30) {
            pal.przesunLewo();
        }
        else {
            pal.przesunPrawo();
        }

        pal.ograniczRuch(WIDTH);

        std::cout << "Krok " << krok << ": x=" << pal.getX()
            << ", y=" << pal.getY()
            << ", szerokosc=" << pal.getSzerokosc();

        if (pal.getX() - pal.getSzerokosc() / 2 <= 0) {
            std::cout << " LEWA GRANICA";
        }
        if (pal.getX() + pal.getSzerokosc() / 2 >= WIDTH) {
            std::cout << " PRAWA GRANICA";
        }

        std::cout << "\n";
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

    symulacjaPaletki();

    return 0;
};