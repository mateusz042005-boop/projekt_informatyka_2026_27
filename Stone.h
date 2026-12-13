#ifndef STONE_H
#define STONE_H

#include <SFML/Graphics.hpp>
#include <array>

class Stone {
private:
    sf::RectangleShape m_shape;
    int m_punktyZycia;
    bool m_jestZniszczony;
    static const std::array<sf::Color, 4> m_colorLUT;

    void aktualizujKolor();

public:
    Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }
    sf::Vector2f getPosition() const { return m_shape.getPosition(); }
    sf::FloatRect getGlobalBounds() const { return m_shape.getGlobalBounds(); }
    void draw(sf::RenderTarget& target) const;
};

#endif