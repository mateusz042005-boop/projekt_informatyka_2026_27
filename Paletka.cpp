#include "Paletka.h"

Paletka::Paletka(float x, float y, float szerokosc, float wysokosc, float predkosc)
    : m_x(x), m_y(y), m_szerokosc(szerokosc), m_wysokosc(wysokosc), m_predkosc(predkosc)
{
}

void Paletka::moveLeft(float dt)
{
    m_x -= m_predkosc * dt;
}

void Paletka::moveRight(float dt)
{
    m_x += m_predkosc * dt;
}

void Paletka::clampToBounds(float windowWidth)
{
    const float halfW = m_szerokosc / 2.f;
    if (m_x - halfW < 0.f)
    {
        m_x = halfW;
    }
    else if (m_x + halfW > windowWidth)
    {
        m_x = windowWidth - halfW;
    }
}

void Paletka::setPosition(Vec2 pos)
{
    m_x = pos.x;
    m_y = pos.y;
}