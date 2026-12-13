#ifndef PALETKA_H
#define PALETKA_H

#include <SFML/Graphics.hpp>

class Paletka {
private:
    sf::RectangleShape m_shape;
    float m_predkosc;

public:
    Paletka(float start_x, float start_y, float szer, float wys, float predk);

    void moveLeft(float dt);
    void moveRight(float dt);
    void clampToBounds(float width);
    void setPosition(const sf::Vector2f& pos);
    void draw(sf::RenderTarget& target) const;

    float getX() const { return m_shape.getPosition().x; }
    float getY() const { return m_shape.getPosition().y; }
    float getSzerokosc() const { return m_shape.getSize().x; }
    float getWysokosc() const { return m_shape.getSize().y; }
    sf::Vector2f getPosition() const { return m_shape.getPosition(); }
    sf::FloatRect getGlobalBounds() const { return m_shape.getGlobalBounds(); }
};

#endif