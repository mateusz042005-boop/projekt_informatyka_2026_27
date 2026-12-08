#ifndef PILKA_H
#define PILKA_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include "Paletka.h"

class Pilka {
private:
    float x, y;
    float radius;
    sf::CircleShape shape;

public:
    float vx, vy;

    Pilka(float startX, float startY, float startVx, float startVy, float r)
        : x(startX), y(startY), radius(r), vx(startVx), vy(startVy)
    {
        shape.setRadius(radius);
        shape.setOrigin({radius, radius});
        shape.setPosition({x, y});
        shape.setFillColor(sf::Color::White);
    }

    void move() {
        x += vx;
        y += vy;
        shape.setPosition({x, y});
    }

    void bounceX() {
        vx = -vx;
    }

    void bounceY() {
        vy = -vy;
    }

    void collideWalls(float width, float height) {
        (void)height;
        if (x - radius <= 0.f) {
            bounceX();
            x = radius;
        } else if (x + radius >= width) {
            bounceX();
            x = width - radius;
        }

        if (y - radius <= 0.f) {
            bounceY();
            y = radius;
        }
        shape.setPosition({x, y});
    }

    bool collidePaddle(const Paletka& p) {
        float palX = p.getX();
        float palY = p.getY();
        float palW = p.getSzerokosc();
        float palH = p.getWysokosc();

        if (x >= palX - palW / 2.f && x <= palX + palW / 2.f) {
            if ((y + radius) >= (palY - palH / 2.f) && (y - radius) < (palY - palH / 2.f)) {
                vy = -std::abs(vy);
                y = (palY - palH / 2.f) - radius;
                shape.setPosition({x, y});
                return true;
            }
        }
        return false;
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
    }

    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }

    sf::Vector2f getPosition() const { return shape.getPosition(); }
    sf::Vector2f getVelocity() const { return {vx, vy}; }
    
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel) {
        x = pos.x;
        y = pos.y;
        vx = vel.x;
        vy = vel.y;
        shape.setPosition(pos);
    }
};

#endif