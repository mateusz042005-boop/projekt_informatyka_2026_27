#include "ScoreBoard.h"
#include <algorithm>
#include <ctime>
#include <fstream>
#include <iostream>

ScoreBoard::ScoreBoard(float width, float height)
    : m_width(width), m_height(height)
{
    if (m_font.openFromFile("arial.ttf") ||
        m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        m_fontLoaded = true;

        m_titleText.emplace(m_font, "Najlepsze wyniki", 36);
        m_titleText->setFillColor(sf::Color::Cyan);
        m_titleText->setStyle(sf::Text::Bold);
        m_titleText->setPosition({m_width / 3.f - 30.f, 40.f});

        m_footerText.emplace(m_font, "R - reset wynikow   |   ESC - powrot do menu", 20);
        m_footerText->setFillColor(sf::Color(180, 180, 180));
        m_footerText->setPosition({m_width / 4.f - 20.f, m_height - 55.f});
    }
    else
    {
        std::cerr << "Blad ladowania czcionki arial.ttf w ScoreBoard!" << std::endl;
    }

    odswiezTeksty();
}

std::string ScoreBoard::pobierzAktualnaDate()
{
    std::time_t teraz = std::time(nullptr);
    std::tm* czasLokalny = std::localtime(&teraz);
    if (czasLokalny == nullptr) {
        return "0000-00-00";
    }

    char bufor[11];
    std::strftime(bufor, sizeof(bufor), "%Y-%m-%d", czasLokalny);
    return std::string(bufor);
}

std::string ScoreBoard::pobierzAktualnaGodzine()
{
    std::time_t teraz = std::time(nullptr);
    std::tm* czasLokalny = std::localtime(&teraz);
    if (czasLokalny == nullptr) {
        return "00:00";
    }

    char bufor[6];
    std::strftime(bufor, sizeof(bufor), "%H:%M", czasLokalny);
    return std::string(bufor);
}

void ScoreBoard::addScore(int score, const std::string& date, const std::string& time)
{
    if (score < 0) {
        return;
    }

    std::string dataWpisu = date.empty() ? pobierzAktualnaDate() : date;
    std::string godzinaWpisu = time.empty() ? pobierzAktualnaGodzine() : time;
    m_scores.push_back({score, dataWpisu, godzinaWpisu});

    std::sort(m_scores.begin(), m_scores.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.points > b.points;
              });

    if (m_scores.size() > MAX_SCORES) {
        m_scores.resize(MAX_SCORES);
    }

    odswiezTeksty();
}

void ScoreBoard::clear()
{
    m_scores.clear();
    odswiezTeksty();
}

bool ScoreBoard::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::vector<ScoreEntry> tempScores;
    int value = 0;
    std::string date;
    std::string time;

    while (file >> value) {
        if (!(file >> date >> time) || value < 0) {
            return false;
        }
        tempScores.push_back({value, date, time});
    }

    if (!file.eof()) {
        return false;
    }

    std::sort(tempScores.begin(), tempScores.end(),
              [](const ScoreEntry& a, const ScoreEntry& b) {
                  return a.points > b.points;
              });

    if (tempScores.size() > MAX_SCORES) {
        tempScores.resize(MAX_SCORES);
    }

    m_scores = tempScores;
    odswiezTeksty();
    return true;
}

bool ScoreBoard::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file) {
        return false;
    }

    for (const auto& entry : m_scores) {
        file << entry.points << " " << entry.date << " " << entry.time << "\n";
    }

    return static_cast<bool>(file);
}

void ScoreBoard::odswiezTeksty()
{
    if (!m_fontLoaded) {
        return;
    }

    m_scoreTexts.clear();

    if (m_scores.empty()) {
        m_scoreTexts.emplace_back(m_font, "Brak zapisanych wynikow", 24);
        m_scoreTexts.back().setFillColor(sf::Color::White);
        m_scoreTexts.back().setPosition({m_width / 3.f - 10.f, 150.f});
        return;
    }

    m_scoreTexts.reserve(m_scores.size());
    for (std::size_t i = 0; i < m_scores.size(); ++i) {
        std::string linia = std::to_string(i + 1) + ".  "
                          + std::to_string(m_scores[i].points) + " pkt   ("
                          + m_scores[i].date + " " + m_scores[i].time + ")";
        m_scoreTexts.emplace_back(m_font, linia, 24);
        m_scoreTexts.back().setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
        m_scoreTexts.back().setPosition({m_width / 4.f, 125.f + static_cast<float>(i) * 38.f});
    }
}

void ScoreBoard::draw(sf::RenderTarget& target) const
{
    if (m_titleText) {
        target.draw(*m_titleText);
    }
    for (const auto& text : m_scoreTexts) {
        target.draw(text);
    }
    if (m_footerText) {
        target.draw(*m_footerText);
    }
}