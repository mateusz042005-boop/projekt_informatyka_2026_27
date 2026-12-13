#include "ScoreBoard.h"
#include <algorithm>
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

        m_footerText.emplace(m_font, "ESC - powrot do menu", 20);
        m_footerText->setFillColor(sf::Color(180, 180, 180));
        m_footerText->setPosition({m_width / 3.f, m_height - 55.f});
    }
    else
    {
        std::cerr << "Blad ladowania czcionki arial.ttf w ScoreBoard!" << std::endl;
    }

    odswiezTeksty();
}

void ScoreBoard::addScore(int score)
{
    if (score < 0) {
        return;
    }

    m_scores.push_back(score);
    std::sort(m_scores.begin(), m_scores.end(),
              [](int a, int b) { return a > b; });

    if (m_scores.size() > MAX_SCORES) {
        m_scores.resize(MAX_SCORES);
    }

    odswiezTeksty();
}

bool ScoreBoard::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file) {
        return false;
    }

    std::vector<int> tempScores;
    int value = 0;
    while (file >> value) {
        if (value < 0) {
            return false;
        }
        tempScores.push_back(value);
    }

    if (!file.eof()) {
        return false;
    }

    std::sort(tempScores.begin(), tempScores.end(),
              [](int a, int b) { return a > b; });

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

    for (int score : m_scores) {
        file << score << "\n";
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
        std::string linia = std::to_string(i + 1) + ".  " + std::to_string(m_scores[i]) + " pkt";
        m_scoreTexts.emplace_back(m_font, linia, 24);
        m_scoreTexts.back().setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
        m_scoreTexts.back().setPosition({m_width / 3.f + 20.f, 125.f + static_cast<float>(i) * 38.f});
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