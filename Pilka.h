#ifndef PILKA_H
#define PILKA_H

#include <SFML/Graphics.hpp>
#include "Paletka.h"

class Pilka {
private:
    sf::CircleShape m_shape;
    sf::Vector2f m_velocity;

public:
    Pilka(float startX, float startY, float startVx, float startVy, float r);

    void move(float dt);
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);
    void draw(sf::RenderTarget& target) const;

    float getX() const { return m_shape.getPosition().x; }
    float getY() const { return m_shape.getPosition().y; }
    float getVx() const { return m_velocity.x; }
    float getVy() const { return m_velocity.y; }
    float getRadius() const { return m_shape.getRadius(); }
    sf::Vector2f getPosition() const { return m_shape.getPosition(); }
    sf::Vector2f getVelocity() const { return m_velocity; }
    sf::FloatRect getGlobalBounds() const { return m_shape.getGlobalBounds(); }
};

#endif