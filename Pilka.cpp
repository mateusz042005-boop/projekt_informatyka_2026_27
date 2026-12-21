#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float x, float y, float vx, float vy, float radius)
    : m_x(x), m_y(y), m_vx(vx), m_vy(vy), m_radius(radius)
{
}

void Pilka::move(float dt)
{
    m_x += m_vx * dt;
    m_y += m_vy * dt;
}

void Pilka::bounceX()
{
    m_vx = -m_vx;
}

void Pilka::bounceY()
{
    m_vy = -m_vy;
}

void Pilka::collideWalls(float width, float height)
{
    (void)height;

    if (m_x - m_radius <= 0.f)
    {
        m_x = m_radius;
        m_vx = std::abs(m_vx);
    }
    else if (m_x + m_radius >= width)
    {
        m_x = width - m_radius;
        m_vx = -std::abs(m_vx);
    }

    if (m_y - m_radius <= 0.f)
    {
        m_y = m_radius;
        m_vy = std::abs(m_vy);
    }
}

bool Pilka::collidePaddle(const Paletka& p)
{
    const float palX = p.getX();
    const float palY = p.getY();
    const float halfW = p.getSzerokosc() / 2.f;
    const float halfH = p.getWysokosc() / 2.f;

    const bool withinX = (m_x + m_radius >= palX - halfW) && (m_x - m_radius <= palX + halfW);
    const bool hitsTop = (m_vy > 0.f) &&
                         (m_y + m_radius >= palY - halfH) &&
                         (m_y - m_radius <= palY + halfH);

    if (withinX && hitsTop)
    {
        m_vy = -std::abs(m_vy);
        m_y = palY - halfH - m_radius;
        return true;
    }

    return false;
}

void Pilka::reset(Vec2 pos, Vec2 vel)
{
    m_x = pos.x;
    m_y = pos.y;
    m_vx = vel.x;
    m_vy = vel.y;
}