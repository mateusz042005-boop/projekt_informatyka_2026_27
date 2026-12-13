#include "Pilka.h"
#include <cmath>

Pilka::Pilka(float startX, float startY, float startVx, float startVy, float r)
    : m_velocity(startVx, startVy)
{
    m_shape.setRadius(r);
    m_shape.setOrigin({r, r});
    m_shape.setPosition({startX, startY});
    m_shape.setFillColor(sf::Color::White);
}

void Pilka::move(float dt) {
    m_shape.move(m_velocity * dt);
}

void Pilka::bounceX() {
    m_velocity.x = -m_velocity.x;
}

void Pilka::bounceY() {
    m_velocity.y = -m_velocity.y;
}

void Pilka::collideWalls(float width, float height) {
    (void)height;
    sf::Vector2f pos = m_shape.getPosition();
    const float r = m_shape.getRadius();

    if (pos.x - r <= 0.f) {
        m_velocity.x = std::abs(m_velocity.x);
        pos.x = r;
    } else if (pos.x + r >= width) {
        m_velocity.x = -std::abs(m_velocity.x);
        pos.x = width - r;
    }

    if (pos.y - r <= 0.f) {
        m_velocity.y = std::abs(m_velocity.y);
        pos.y = r;
    }

    m_shape.setPosition(pos);
}

bool Pilka::collidePaddle(const Paletka& p) {
    sf::Vector2f pos = m_shape.getPosition();
    const float r = m_shape.getRadius();
    const float palX = p.getX();
    const float palY = p.getY();
    const float palW = p.getSzerokosc();
    const float palH = p.getWysokosc();

    if (pos.x >= palX - palW / 2.f && pos.x <= palX + palW / 2.f) {
        if ((pos.y + r) >= (palY - palH / 2.f) && (pos.y - r) < (palY - palH / 2.f)) {
            m_velocity.y = -std::abs(m_velocity.y);
            pos.y = (palY - palH / 2.f) - r;
            m_shape.setPosition(pos);
            return true;
        }
    }
    return false;
}

void Pilka::reset(const sf::Vector2f& pos, const sf::Vector2f& vel) {
    m_shape.setPosition(pos);
    m_velocity = vel;
}

void Pilka::draw(sf::RenderTarget& target) const {
    target.draw(m_shape);
}