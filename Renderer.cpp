#include "Renderer.h"
#include <algorithm>
#include <iostream>

const std::array<sf::Color, 4> Renderer::m_blockColors = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue
};

Renderer::Renderer(unsigned int width, unsigned int height, const std::string& title)
    : m_window(sf::VideoMode({width, height}), title),
      m_width(static_cast<float>(width)),
      m_height(static_cast<float>(height))
{
    m_window.setFramerateLimit(60);
    m_window.setKeyRepeatEnabled(false);

    if (m_font.openFromFile("arial.ttf") ||
        m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        m_fontLoaded = true;
    }
    else
    {
        std::cerr << "Blad ladowania czcionki arial.ttf w Renderer!" << std::endl;
    }
}

void Renderer::wycentrujTekst(sf::Text& text, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({m_width / 2.f, y});
}

void Renderer::render(const Control& control)
{
    m_window.clear();

    const AppState state = control.getState();
    if (state == AppState::Menu)
        drawMenu(control.getMenu());
    else if (state == AppState::Playing)
        drawGame(control.getGame());
    else if (state == AppState::GameEnd)
        drawEndScreen(control.getEndScreen());
    else if (state == AppState::Scores)
        drawScoreBoard(control.getScoreBoard());

    m_window.display();
}

void Renderer::drawMenu(const Menu& menu)
{
    if (!m_fontLoaded) return;

    const auto& items = menu.getItems();
    const int selected = menu.getSelectedItem();
    const float stepY = m_height / static_cast<float>(items.size() + 1);

    for (std::size_t i = 0; i < items.size(); ++i)
    {
        sf::Text text(m_font, items[i], 30);
        if (static_cast<int>(i) == selected)
        {
            text.setFillColor(sf::Color::Cyan);
            text.setStyle(sf::Text::Bold);
        }
        else
        {
            text.setFillColor(sf::Color::White);
            text.setStyle(sf::Text::Regular);
        }
        text.setPosition({m_width / 3.f, stepY * static_cast<float>(i + 1)});
        m_window.draw(text);
    }
}

void Renderer::drawGame(const Game& game)
{
    if (m_fontLoaded)
    {
        sf::Text scoreText(m_font, "Wynik: " + std::to_string(game.getWynik()), 24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setStyle(sf::Text::Bold);
        scoreText.setPosition({15.f, 10.f});
        m_window.draw(scoreText);
    }

    const Paletka& pal = game.getPaletka();
    sf::RectangleShape paddleShape({pal.getSzerokosc(), pal.getWysokosc()});
    paddleShape.setOrigin({pal.getSzerokosc() / 2.f, pal.getWysokosc() / 2.f});
    paddleShape.setPosition({pal.getX(), pal.getY()});
    paddleShape.setFillColor(sf::Color::White);
    m_window.draw(paddleShape);

    const Pilka& ball = game.getPilka();
    const float r = ball.getRadius();
    sf::CircleShape ballShape(r);
    ballShape.setOrigin({r, r});
    ballShape.setPosition({ball.getX(), ball.getY()});
    ballShape.setFillColor(sf::Color::White);
    m_window.draw(ballShape);

    for (const auto& blok : game.getBloki())
    {
        if (blok.isDestroyed()) continue;

        sf::RectangleShape blockShape({blok.getSize().x, blok.getSize().y});
        blockShape.setPosition({blok.getPosition().x, blok.getPosition().y});
        const int hpIdx = std::clamp(blok.getHP(), 0, 3);
        blockShape.setFillColor(m_blockColors[static_cast<std::size_t>(hpIdx)]);
        m_window.draw(blockShape);
    }

    if (game.isPaused())
    {
        sf::RectangleShape overlay({m_width, m_height});
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        m_window.draw(overlay);

        if (m_fontLoaded)
        {
            sf::Text title(m_font, "PAUZA", 48);
            title.setFillColor(sf::Color::Yellow);
            title.setStyle(sf::Text::Bold);
            wycentrujTekst(title, m_height * 0.42f);
            m_window.draw(title);

            sf::Text hint(m_font, "SPACJA - wznow  |  F5 - zapisz  |  ESC - menu", 20);
            hint.setFillColor(sf::Color::White);
            wycentrujTekst(hint, m_height * 0.54f);
            m_window.draw(hint);
        }
    }
}

void Renderer::drawEndScreen(const EndScreen& endScreen)
{
    if (!m_fontLoaded) return;

    sf::Text title(m_font, endScreen.isVictory() ? "GRATULACJE! WYGRANA!" : "PRZEGRANA!", 44);
    title.setFillColor(endScreen.isVictory() ? sf::Color::Green : sf::Color::Red);
    title.setStyle(sf::Text::Bold);
    wycentrujTekst(title, m_height * 0.35f);
    m_window.draw(title);

    sf::Text scoreText(m_font, "Twoj wynik: " + std::to_string(endScreen.getScore()) + " pkt", 28);
    scoreText.setFillColor(sf::Color::White);
    wycentrujTekst(scoreText, m_height * 0.50f);
    m_window.draw(scoreText);

    sf::Text hint(m_font, "Nacisnij ENTER lub poczekaj...", 20);
    hint.setFillColor(sf::Color(180, 180, 180));
    wycentrujTekst(hint, m_height * 0.68f);
    m_window.draw(hint);
}

void Renderer::drawScoreBoard(const ScoreBoard& scoreBoard)
{
    if (!m_fontLoaded) return;

    sf::Text title(m_font, "Najlepsze wyniki", 36);
    title.setFillColor(sf::Color::Cyan);
    title.setStyle(sf::Text::Bold);
    title.setPosition({m_width / 3.f - 30.f, 40.f});
    m_window.draw(title);

    const auto& scores = scoreBoard.getScores();
    if (scores.empty())
    {
        sf::Text emptyText(m_font, "Brak zapisanych wynikow", 24);
        emptyText.setFillColor(sf::Color::White);
        emptyText.setPosition({m_width / 3.f - 10.f, 150.f});
        m_window.draw(emptyText);
    }
    else
    {
        for (std::size_t i = 0; i < scores.size(); ++i)
        {
            std::string linia = std::to_string(i + 1) + ".  "
                              + std::to_string(scores[i].points) + " pkt   ("
                              + scores[i].date + " " + scores[i].time + ")";
            sf::Text row(m_font, linia, 24);
            row.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
            row.setPosition({m_width / 4.f, 125.f + static_cast<float>(i) * 38.f});
            m_window.draw(row);
        }
    }

    sf::Text footer(m_font, "R - reset wynikow   |   ESC - powrot do menu", 20);
    footer.setFillColor(sf::Color(180, 180, 180));
    footer.setPosition({m_width / 4.f - 20.f, m_height - 55.f});
    m_window.draw(footer);
}