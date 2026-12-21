#ifndef RENDERER_H
#define RENDERER_H

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include "Control.h"

class Renderer {
private:
    sf::RenderWindow m_window;
    float m_width;
    float m_height;
    sf::Font m_font;
    bool m_fontLoaded = false;

    static const std::array<sf::Color, 4> m_blockColors;

    void wycentrujTekst(sf::Text& text, float y) const;
    void drawMenu(const Menu& menu);
    void drawGame(const Game& game);
    void drawEndScreen(const EndScreen& endScreen);
    void drawScoreBoard(const ScoreBoard& scoreBoard);

public:
    Renderer(unsigned int width, unsigned int height, const std::string& title = "Arkanoid");

    bool isOpen() const { return m_window.isOpen(); }
    void close() { m_window.close(); }
    sf::WindowBase& getWindow() { return m_window; }

    void render(const Control& control);
};

#endif