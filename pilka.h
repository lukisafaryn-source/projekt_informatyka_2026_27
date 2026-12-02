#include <string>

class Pilka {
private:
    int x, y;
    int vx, vy;
    int radius;

public:
    Pilka(int startX, int startY, int startVx, int startVy, int r)
        : x(startX), y(startY), vx(startVx), vy(startVy), radius(r) {
    }

    void przesun() {
        x += vx;
        y += vy;
    }

    void odbijX() { vx = -vx; }

    void odbijY() { vy = -vy; }

    std::string kolizjaSciana(int width, int height) {
        std::string komunikat;

        if ((x - radius <= 0 && vx < 0) || (x + radius >= width && vx > 0)) {
            odbijX();
            komunikat += " HIT X-WALL";
        }

        if ((y - radius <= 0 && vy < 0) || (y + radius >= height && vy > 0)) {
            odbijY();
            komunikat += " HIT Y-WALL";
        }

        return komunikat;
    }

    int getX() const { return x; }
    int getY() const { return y; }
    int getVx() const { return vx; }
    int getVy() const { return vy; }
    int getRadius() const { return radius; }
};