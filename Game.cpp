#include "Game.h"
#include <algorithm>
#include <iostream>

Game::Game()
    : m_paletka(400.f, 550.f, 100.f, 20.f, 8.f),
      m_pilka(400.f, 350.f, 4.f, -3.f, 8.f)
{
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + 2.f);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (m_isGameOver) {
        return;
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        m_paletka.moveRight();
    }

    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
        //m_pilka.vx += m_pilka.vx * 0.1f;
        //m_pilka.vy += m_pilka.vy * 0.1f;
        m_odbicia += 1;
    }

    sf::FloatRect ballBounds(
        {m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
        {m_pilka.getRadius() * 2.f, m_pilka.getRadius() * 2.f}
    );

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (blok.getGlobalBounds().findIntersection(ballBounds).has_value()) {
                blok.trafienie();
                m_pilka.bounceY();
                break;
            }
        }
    }

    // Usuwanie zniszczonych bloków
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& b) { return b.isDestroyed(); }),
        m_bloki.end());

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        std::cout << "Liczba odbić: " << m_odbicia << "\n";
        m_isGameOver = true;
    }

    m_frameCounter++;
    if (m_frameCounter >= 30) {
        std::cout << "x=" << m_pilka.getX()
                  << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx()
                  << " vy=" << m_pilka.getVy() << std::endl;
        m_frameCounter = 0;
    }
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
}