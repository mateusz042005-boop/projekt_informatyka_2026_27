#include "Paletka.h"

Paletka::Paletka(float start_x, float start_y, float szer, float wys, float predk)
    : m_predkosc(predk)
{
    m_shape.setSize({szer, wys});
    m_shape.setOrigin({szer / 2.f, wys / 2.f});
    m_shape.setPosition({start_x, start_y});
    m_shape.setFillColor(sf::Color::Green);
}

void Paletka::moveLeft(float dt) {
    m_shape.move({-m_predkosc * dt, 0.f});
}

void Paletka::moveRight(float dt) {
    m_shape.move({m_predkosc * dt, 0.f});
}

void Paletka::clampToBounds(float width) {
    sf::Vector2f pos = m_shape.getPosition();
    const float halfW = m_shape.getSize().x / 2.f;

    if (pos.x - halfW < 0.f) {
        pos.x = halfW;
    } else if (pos.x + halfW > width) {
        pos.x = width - halfW;
    }

    m_shape.setPosition(pos);
}

void Paletka::setPosition(const sf::Vector2f& pos) {
    m_shape.setPosition(pos);
}

void Paletka::draw(sf::RenderTarget& target) const {
    target.draw(m_shape);
}