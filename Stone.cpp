#include "Stone.h"

Stone::Stone(Vec2 startPos, Vec2 rozmiar, int L)
    : m_pos(startPos),
      m_size(rozmiar),
      m_punktyZycia(L > 0 ? L : 0),
      m_jestZniszczony(L <= 0)
{
}

void Stone::trafienie()
{
    if (m_jestZniszczony)
    {
        return;
    }

    --m_punktyZycia;
    if (m_punktyZycia <= 0)
    {
        m_punktyZycia = 0;
        m_jestZniszczony = true;
    }
}