#ifndef STONE_H
#define STONE_H

#include "Types.h"

class Stone {
private:
    Vec2 m_pos;
    Vec2 m_size;
    int m_punktyZycia;
    bool m_jestZniszczony;

public:
    Stone(Vec2 startPos, Vec2 rozmiar, int L);

    void trafienie();
    bool isDestroyed() const { return m_jestZniszczony; }
    int getHP() const { return m_punktyZycia; }
    Vec2 getPosition() const { return m_pos; }
    Vec2 getSize() const { return m_size; }
    Rect getBounds() const { return {m_pos.x, m_pos.y, m_size.x, m_size.y}; }
};

#endif