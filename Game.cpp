#include "Game.h"
#include <algorithm>
#include <iostream>
#include <random>

Game::Game()
    : m_paletka(PADDLE_START_X, PADDLE_START_Y, 100.f, 20.f, PADDLE_SPEED),
      m_pilka(BALL_START_X, BALL_START_Y, losujStartoweVx(), BALL_START_VY, 8.f)
{
    m_pauseOverlay.setSize({WIDTH, HEIGHT});
    m_pauseOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    if (m_font.openFromFile("arial.ttf") || m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        m_scoreText.emplace(m_font, "Wynik: 0", 24);
        m_scoreText->setFillColor(sf::Color::White);
        m_scoreText->setStyle(sf::Text::Bold);
        m_scoreText->setPosition({15.f, 10.f});

        m_pauseTitleText.emplace(m_font, "PAUZA", 48);
        m_pauseTitleText->setFillColor(sf::Color::Yellow);
        m_pauseTitleText->setStyle(sf::Text::Bold);
        wycentrujTekst(*m_pauseTitleText, HEIGHT * 0.42f);

        m_pauseHintText.emplace(m_font, "SPACJA - wznow  |  F5 - zapisz  |  ESC - menu", 20);
        m_pauseHintText->setFillColor(sf::Color::White);
        wycentrujTekst(*m_pauseHintText, HEIGHT * 0.54f);
    }
    else
    {
        std::cerr << "Blad ladowania czcionki arial.ttf w Game!" << std::endl;
    }

    initBlocks();
}

void Game::initBlocks() {
    m_bloki.clear();
    m_bloki.reserve(ILOSC_KOLUMN * ILOSC_WIERSZY);

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + ODSTEP_BLOKOW);
            float posY = 50.f + y * (ROZMIAR_BLOKU_Y + ODSTEP_BLOKOW);
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;
            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::aktualizujTekstWyniku() {
    if (m_scoreText) {
        m_scoreText->setString("Wynik: " + std::to_string(m_wynik));
    }
}

void Game::reset() {
    m_paletka.setPosition({PADDLE_START_X, PADDLE_START_Y});
    m_pilka.reset({BALL_START_X, BALL_START_Y}, {losujStartoweVx(), BALL_START_VY});
    m_wynik = 0;
    m_odbicia = 0;
    m_isGameOver = false;
    m_isVictory = false;
    m_isPaused = false;
    initBlocks();
    aktualizujTekstWyniku();
}

void Game::update(sf::Time dt, int paddleDir) {
    if (m_isGameOver || m_isVictory || m_isPaused) {
        return;
    }

    float dtSec = dt.asSeconds();
    if (dtSec > 0.05f) {
        dtSec = 0.05f;
    }

    if (paddleDir < 0) {
        m_paletka.moveLeft(dtSec);
    } else if (paddleDir > 0) {
        m_paletka.moveRight(dtSec);
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move(dtSec);
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        m_odbicia += 1;
    }

    const sf::FloatRect ballBounds = m_pilka.getGlobalBounds();
    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            if (const auto overlap = blok.getGlobalBounds().findIntersection(ballBounds)) {
                m_wynik += blok.getHP();
                blok.trafienie();
                aktualizujTekstWyniku();

                if (overlap->size.x < overlap->size.y) {
                    m_pilka.bounceX();
                } else {
                    m_pilka.bounceY();
                }
                break;
            }
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
        [](const Stone& b) { return b.isDestroyed(); }),
        m_bloki.end());

    if (m_bloki.empty()) {
        m_isVictory = true;
        return;
    }

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        m_isGameOver = true;
    }
}

void Game::wycentrujTekst(sf::Text& text, float y) const {
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({WIDTH / 2.f, y});
}

void Game::togglePause() {
    if (m_isGameOver || m_isVictory) {
        return;
    }
    m_isPaused = !m_isPaused;
}

void Game::setPaused(bool paused) {
    if (m_isGameOver || m_isVictory) {
        m_isPaused = false;
        return;
    }
    m_isPaused = paused;
}

void Game::render(sf::RenderTarget& target) const {
    if (m_scoreText) {
        target.draw(*m_scoreText);
    }
    m_paletka.draw(target);
    m_pilka.draw(target);
    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }

    if (m_isPaused) {
        target.draw(m_pauseOverlay);
        if (m_pauseTitleText) {
            target.draw(*m_pauseTitleText);
        }
        if (m_pauseHintText) {
            target.draw(*m_pauseHintText);
        }
    }
}

GameState Game::createSnapshot() const {
    return GameState(m_paletka, m_pilka, m_bloki, m_wynik);
}

void Game::applySnapshot(const GameState& state) {
    const sf::Vector2f blockSize(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
    state.apply(m_paletka, m_pilka, m_bloki, blockSize);
    m_wynik = state.getScore();
    m_odbicia = 0;
    m_isGameOver = false;
    m_isVictory = m_bloki.empty();
    m_isPaused = false;
    aktualizujTekstWyniku();
}

bool Game::saveGame(const std::string& filename) const {
    GameState state = createSnapshot();
    return state.saveToFile(filename);
}

bool Game::loadGame(const std::string& filename) {
    GameState loadedState;
    if (!loadedState.loadFromFile(filename)) {
        return false;
    }
    applySnapshot(loadedState);
    return true;
}

float Game::losujStartoweVx() {
    static std::mt19937 gen(std::random_device{}());
    static std::uniform_int_distribution<int> dist(0, 1);
    return (dist(gen) == 0) ? -BALL_START_VX : BALL_START_VX;
}