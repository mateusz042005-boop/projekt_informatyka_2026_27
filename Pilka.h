#ifndef PILKA_H
#define PILKA_H

#include "Paletka.h"
#include "Types.h"

class Pilka {
private:
    float m_x;
    float m_y;
    float m_vx;
    float m_vy;
    float m_radius;

public:
    Pilka(float x, float y, float vx, float vy, float radius);

    void move(float dt);
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka& p);
    void reset(Vec2 pos, Vec2 vel);

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getVx() const { return m_vx; }
    float getVy() const { return m_vy; }
    float getRadius() const { return m_radius; }
    Vec2 getPosition() const { return {m_x, m_y}; }
    Vec2 getVelocity() const { return {m_vx, m_vy}; }
    Rect getBounds() const { return {m_x - m_radius, m_y - m_radius, m_radius * 2.f, m_radius * 2.f}; }
};

#endif