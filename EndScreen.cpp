#include "EndScreen.h"
#include <iostream>

EndScreen::EndScreen(float width, float height, float durationSeconds)
    : m_width(width), m_height(height), m_duration(durationSeconds)
{
    if (m_font.openFromFile("arial.ttf") ||
        m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        m_fontLoaded = true;

        m_titleText.emplace(m_font, "", 44);
        m_titleText->setStyle(sf::Text::Bold);

        m_scoreText.emplace(m_font, "", 28);
        m_scoreText->setFillColor(sf::Color::White);

        m_hintText.emplace(m_font, "Nacisnij ENTER lub poczekaj...", 20);
        m_hintText->setFillColor(sf::Color(180, 180, 180));
        wycentrujTekst(*m_hintText, m_height * 0.68f);
    }
    else
    {
        std::cerr << "Blad ladowania czcionki arial.ttf w EndScreen!" << std::endl;
    }
}

void EndScreen::wycentrujTekst(sf::Text& text, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({m_width / 2.f, y});
}

void EndScreen::show(bool victory, int score)
{
    m_isVictory = victory;
    m_elapsed = 0.f;
    m_finished = false;

    if (!m_fontLoaded) {
        return;
    }

    if (victory) {
        m_titleText->setString("GRATULACJE! WYGRANA!");
        m_titleText->setFillColor(sf::Color::Green);
    } else {
        m_titleText->setString("PRZEGRANA!");
        m_titleText->setFillColor(sf::Color::Red);
    }
    wycentrujTekst(*m_titleText, m_height * 0.35f);

    m_scoreText->setString("Twoj wynik: " + std::to_string(score) + " pkt");
    wycentrujTekst(*m_scoreText, m_height * 0.50f);
}

void EndScreen::update(sf::Time dt)
{
    if (m_finished) {
        return;
    }

    float dtSec = dt.asSeconds();
    if (dtSec > 0.f) {
        m_elapsed += dtSec;
    }

    if (m_elapsed >= m_duration) {
        m_finished = true;
    }
}

void EndScreen::skip()
{
    m_finished = true;
}

void EndScreen::draw(sf::RenderTarget& target) const
{
    if (m_titleText) {
        target.draw(*m_titleText);
    }
    if (m_scoreText) {
        target.draw(*m_scoreText);
    }
    if (m_hintText) {
        target.draw(*m_hintText);
    }
}