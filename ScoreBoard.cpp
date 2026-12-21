#include "ScoreBoard.h"
#include <algorithm>
#include <ctime>
#include <fstream>

std::string ScoreBoard::pobierzAktualnaDate()
{
    std::time_t teraz = std::time(nullptr);
    std::tm* czasLokalny = std::localtime(&teraz);
    if (czasLokalny == nullptr) return "0000-00-00";

    char bufor[11];
    std::strftime(bufor, sizeof(bufor), "%Y-%m-%d", czasLokalny);
    return std::string(bufor);
}

std::string ScoreBoard::pobierzAktualnaGodzine()
{
    std::time_t teraz = std::time(nullptr);
    std::tm* czasLokalny = std::localtime(&teraz);
    if (czasLokalny == nullptr) return "00:00";

    char bufor[6];
    std::strftime(bufor, sizeof(bufor), "%H:%M", czasLokalny);
    return std::string(bufor);
}

void ScoreBoard::addScore(int score, const std::string& date, const std::string& time)
{
    if (score < 0) return;

    std::string dataWpisu = date.empty() ? pobierzAktualnaDate() : date;
    std::string godzinaWpisu = time.empty() ? pobierzAktualnaGodzine() : time;
    m_scores.push_back({score, dataWpisu, godzinaWpisu});

    std::sort(m_scores.begin(), m_scores.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.points > b.points;
              });

    if (m_scores.size() > MAX_SCORES)
    {
        m_scores.resize(MAX_SCORES);
    }
}

void ScoreBoard::clear()
{
    m_scores.clear();
}

bool ScoreBoard::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file) return false;

    std::vector<ScoreEntry> tempScores;
    int value = 0;
    std::string date;
    std::string time;

    while (file >> value)
    {
        if (!(file >> date >> time) || value < 0)
        {
            return false;
        }
        tempScores.push_back({value, date, time});
    }

    if (!file.eof()) return false;

    std::sort(tempScores.begin(), tempScores.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.points > b.points;
              });

    if (tempScores.size() > MAX_SCORES)
    {
        tempScores.resize(MAX_SCORES);
    }

    m_scores = tempScores;
    return true;
}

bool ScoreBoard::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file) return false;

    for (const auto& entry : m_scores)
    {
        file << entry.points << " " << entry.date << " " << entry.time << "\n";
    }

    return static_cast<bool>(file);
}