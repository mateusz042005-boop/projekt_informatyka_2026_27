#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

class ScoreBoard {
private:
    static constexpr std::size_t MAX_SCORES = 10;

    float m_width;
    float m_height;
    sf::Font m_font;
    bool m_fontLoaded = false;
    std::optional<sf::Text> m_titleText;
    std::optional<sf::Text> m_footerText;
    std::vector<sf::Text> m_scoreTexts;
    std::vector<int> m_scores;

    void odswiezTeksty();

public:
    ScoreBoard(float width, float height);

    void addScore(int score);
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    const std::vector<int>& getScores() const { return m_scores; }
    void draw(sf::RenderTarget& target) const;
};

#endif