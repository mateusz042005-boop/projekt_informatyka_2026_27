#include "App.h"
#include <SFML/System/Clock.hpp>

App::App(unsigned int width, unsigned int height)
    : m_renderer(width, height, "Arkanoid")
{
}

void App::run()
{
    sf::Clock deltaClock;

    while (m_renderer.isOpen())
    {
        const float dtSec = deltaClock.restart().asSeconds();
        processInput();
        if (!m_renderer.isOpen())
        {
            break;
        }
        update(dtSec);
        render();
    }
}

void App::processInput()
{
    bool windowClosed = false;
    const auto actions = m_input.pollActions(m_renderer.getWindow(), windowClosed);
    if (windowClosed)
    {
        m_renderer.close();
        return;
    }

    for (InputAction action : actions)
    {
        m_control.handleAction(action);
    }

    if (m_control.isExiting())
    {
        m_renderer.close();
    }
}

void App::update(float dtSec)
{
    const int paddleDir =
        (m_control.getState() == AppState::Playing) ? m_input.getPaddleDirection() : 0;

    m_control.update(dtSec, paddleDir);
}

void App::render()
{
    m_renderer.render(m_control);
}