#pragma once
class Paletka {
private:
    int x;
    int y;
    int szerokosc;
    int vx;

public:
    Paletka(int startX, int startY, int szer, int predkosc)
        : x(startX), y(startY), szerokosc(szer), vx(predkosc) {
    }

    void przesunLewo() {
        x -= vx;
    }

    void przesunPrawo() {
        x += vx;
    }

    void ograniczRuch(int width) {
        if (x - szerokosc / 2 < 0) {
            x = szerokosc / 2;
        }
        if (x + szerokosc / 2 > width) {
            x = width - szerokosc / 2;
        }
    }

    int getX() const { return x; }
    int getY() const { return y; }
    int getSzerokosc() const { return szerokosc; }
};