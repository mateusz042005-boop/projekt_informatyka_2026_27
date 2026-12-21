#ifndef PALETKA_H
#define PALETKA_H

#include "Types.h"

class Paletka {
private:
    float m_x;
    float m_y;
    float m_szerokosc;
    float m_wysokosc;
    float m_predkosc;

public:
    Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc);

    void moveLeft(float dt);
    void moveRight(float dt);
    void clampToBounds(float windowWidth);
    void setPosition(Vec2 pos);

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getSzerokosc() const { return m_szerokosc; }
    float getWysokosc() const { return m_wysokosc; }
    Vec2 getPosition() const { return {m_x, m_y}; }
};

#endif