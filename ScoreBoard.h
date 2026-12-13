#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

struct ScoreEntry {
    int points;
    std::string date;
    std::string time;
};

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
    std::vector<ScoreEntry> m_scores;

    void odswiezTeksty();
    static std::string pobierzAktualnaDate();
    static std::string pobierzAktualnaGodzine();

public:
    ScoreBoard(float width, float height);

    void addScore(int score, const std::string& date = "", const std::string& time = "");
    void clear();
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    const std::vector<ScoreEntry>& getScores() const { return m_scores; }
    void draw(sf::RenderTarget& target) const;
};

#endif