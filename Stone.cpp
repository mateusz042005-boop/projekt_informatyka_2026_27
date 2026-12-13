#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
    : m_punktyZycia(L > 0 ? L : 0), m_jestZniszczony(L <= 0)
{
    m_shape.setPosition(startPos);
    m_shape.setSize(rozmiar);
    m_shape.setOutlineThickness(2.f);
    m_shape.setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

void Stone::trafienie() {
    if (m_jestZniszczony) {
        return;
    }
    m_punktyZycia -= 1;
    if (m_punktyZycia <= 0) {
        m_punktyZycia = 0;
        m_jestZniszczony = true;
    }
    aktualizujKolor();
}

void Stone::aktualizujKolor() {
    if (m_punktyZycia >= 0 && m_punktyZycia < static_cast<int>(m_colorLUT.size())) {
        m_shape.setFillColor(m_colorLUT[m_punktyZycia]);
    } else {
        m_shape.setFillColor(sf::Color::Transparent);
    }
}

void Stone::draw(sf::RenderTarget& target) const {
    if (!m_jestZniszczony) {
        target.draw(m_shape);
    }
}