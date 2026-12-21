#ifndef SCOREBOARD_H
#define SCOREBOARD_H

#include <cstddef>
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
    std::vector<ScoreEntry> m_scores;

    static std::string pobierzAktualnaDate();
    static std::string pobierzAktualnaGodzine();

public:
    ScoreBoard() = default;

    void addScore(int score, const std::string& date = "", const std::string& time = "");
    void clear();
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename) const;
    const std::vector<ScoreEntry>& getScores() const { return m_scores; }
};

#endif