#ifndef ENDSCREEN_H
#define ENDSCREEN_H

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>

class EndScreen {
private:
    static constexpr float DEFAULT_DURATION = 2.5f;

    float m_width;
    float m_height;
    float m_duration;
    float m_elapsed = 0.f;
    bool m_isVictory = false;
    bool m_finished = false;

    sf::Font m_font;
    bool m_fontLoaded = false;
    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_scoreText;
    std::optional<sf::Text> m_hintText;

    void wycentrujTekst(sf::Text& text, float y) const;

public:
    EndScreen(float width, float height, float durationSeconds = DEFAULT_DURATION);

    void show(bool victory, int score);
    void update(sf::Time dt);
    void skip();

    bool isFinished() const { return m_finished; }
    bool isVictory() const { return m_isVictory; }
    void draw(sf::RenderTarget& target) const;
};

#endif