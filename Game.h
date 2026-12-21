#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include "GameState.h"
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "Types.h"

class Game {
private:
    static constexpr float WIDTH = 800.f;
    static constexpr float HEIGHT = 600.f;
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ODSTEP = 2.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * ODSTEP) / ILOSC_KOLUMN;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;

    static constexpr float PADDLE_START_X = 400.f;
    static constexpr float PADDLE_START_Y = 550.f;
    static constexpr float PADDLE_SPEED = 480.f;
    static constexpr float BALL_START_X = 400.f;
    static constexpr float BALL_START_Y = 270.f;
    static constexpr float BALL_START_VX = 240.f;
    static constexpr float BALL_START_VY = 180.f;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    int m_wynik = 0;
    int m_odbicia = 0;
    bool m_isPaused = false;
    bool m_isGameOver = false;
    bool m_isVictory = false;

    void initBlocks();
    static float losujStartoweVx();
    static bool intersectRects(const Rect& a, const Rect& b, float& overlapX, float& overlapY);

public:
    Game();
    void reset();
    void update(float dtSec, int paddleDir = 0);

    void togglePause();
    void setPaused(bool paused);

    bool isPaused() const { return m_isPaused; }
    bool isGameOver() const { return m_isGameOver; }
    bool isVictory() const { return m_isVictory; }
    int getOdbicia() const { return m_odbicia; }
    int getWynik() const { return m_wynik; }

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }

    GameState createSnapshot() const;
    void applySnapshot(const GameState& state);
    bool saveGame(const std::string& filename) const;
    bool loadGame(const std::string& filename);
};

#endif