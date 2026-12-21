#include "Game.h"
#include <algorithm>
#include <random>

Game::Game()
    : m_paletka(PADDLE_START_X, PADDLE_START_Y, 100.f, 20.f, PADDLE_SPEED),
      m_pilka(BALL_START_X, BALL_START_Y, losujStartoweVx(), BALL_START_VY, 8.f)
{
    initBlocks();
}

float Game::losujStartoweVx()
{
    static std::mt19937 gen(std::random_device{}());
    static std::uniform_int_distribution<int> dist(0, 1);
    return (dist(gen) == 0) ? -BALL_START_VX : BALL_START_VX;
}

bool Game::intersectRects(const Rect& a, const Rect& b, float& overlapX, float& overlapY)
{
    const float left   = std::max(a.x, b.x);
    const float right  = std::min(a.x + a.w, b.x + b.w);
    const float top    = std::max(a.y, b.y);
    const float bottom = std::min(a.y + a.h, b.y + b.h);

    if (left < right && top < bottom)
    {
        overlapX = right - left;
        overlapY = bottom - top;
        return true;
    }
    return false;
}

void Game::initBlocks()
{
    m_bloki.clear();
    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y)
    {
        for (int x = 0; x < ILOSC_KOLUMN; ++x)
        {
            const float posX = x * (ROZMIAR_BLOKU_X + ODSTEP);
            const float posY = 50.f + y * (ROZMIAR_BLOKU_Y + ODSTEP);
            const int hp = (y == 0) ? 3 : ((y <= 2) ? 2 : 1);
            m_bloki.emplace_back(Vec2{posX, posY}, Vec2{ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y}, hp);
        }
    }
}

void Game::reset()
{
    m_paletka.setPosition({PADDLE_START_X, PADDLE_START_Y});
    m_pilka.reset({BALL_START_X, BALL_START_Y}, {losujStartoweVx(), BALL_START_VY});
    m_wynik = 0;
    m_odbicia = 0;
    m_isPaused = false;
    m_isGameOver = false;
    m_isVictory = false;
    initBlocks();
}

void Game::togglePause()
{
    if (m_isGameOver || m_isVictory)
    {
        return;
    }
    m_isPaused = !m_isPaused;
}

void Game::setPaused(bool paused)
{
    if (m_isGameOver || m_isVictory)
    {
        m_isPaused = false;
        return;
    }
    m_isPaused = paused;
}

void Game::update(float dtSec, int paddleDir)
{
    if (m_isGameOver || m_isVictory || m_isPaused)
    {
        return;
    }

    if (dtSec > 0.05f)
    {
        dtSec = 0.05f;
    }

    if (paddleDir < 0)
        m_paletka.moveLeft(dtSec);
    else if (paddleDir > 0)
        m_paletka.moveRight(dtSec);
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move(dtSec);
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka))
    {
        ++m_odbicia;
    }

    const Rect ballBounds = m_pilka.getBounds();
    for (auto& blok : m_bloki)
    {
        if (!blok.isDestroyed())
        {
            float overlapX = 0.f;
            float overlapY = 0.f;
            if (intersectRects(blok.getBounds(), ballBounds, overlapX, overlapY))
            {
                m_wynik += blok.getHP();
                blok.trafienie();

                if (overlapX < overlapY)
                    m_pilka.bounceX();
                else
                    m_pilka.bounceY();

                break;
            }
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& b) { return b.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_bloki.empty())
    {
        m_isVictory = true;
    }
    else if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
    {
        m_isGameOver = true;
    }
}

GameState Game::createSnapshot() const
{
    return GameState(m_paletka, m_pilka, m_bloki, m_wynik);
}

void Game::applySnapshot(const GameState& state)
{
    state.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    m_wynik = state.getScore();
    m_isPaused = false;
    m_isGameOver = false;
    m_isVictory = m_bloki.empty();
}

bool Game::saveGame(const std::string& filename) const
{
    return createSnapshot().saveToFile(filename);
}

bool Game::loadGame(const std::string& filename)
{
    GameState state;
    if (!state.loadFromFile(filename))
    {
        return false;
    }
    applySnapshot(state);
    return true;
}