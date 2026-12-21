#include "Input.h"
#include <SFML/Window/Event.hpp>
#include <optional>

std::vector<InputAction> Input::pollActions(sf::WindowBase& window, bool& windowClosed) const
{
    std::vector<InputAction> actions;
    windowClosed = false;

    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            windowClosed = true;
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            InputAction action = mapScancode(keyPressed->scancode);
            if (action != InputAction::None)
            {
                actions.push_back(action);
            }
        }
    }

    return actions;
}

InputAction Input::mapScancode(sf::Keyboard::Scancode scancode) const
{
    if (scancode == sf::Keyboard::Scancode::Up || scancode == sf::Keyboard::Scancode::W)
        return InputAction::MenuUp;
    if (scancode == sf::Keyboard::Scancode::Down || scancode == sf::Keyboard::Scancode::S)
        return InputAction::MenuDown;
    if (scancode == sf::Keyboard::Scancode::Enter)
        return InputAction::Confirm;
    if (scancode == sf::Keyboard::Scancode::Escape)
        return InputAction::Back;
    if (scancode == sf::Keyboard::Scancode::R)
        return InputAction::ResetScores;
    if (scancode == sf::Keyboard::Scancode::P)
        return InputAction::Snapshot;
    if (scancode == sf::Keyboard::Scancode::F5)
        return InputAction::SaveGame;
    if (scancode == sf::Keyboard::Scancode::Space)
        return InputAction::Pause;

    return InputAction::None;
}

int Input::computePaddleDirection(bool leftPressed, bool rightPressed) const
{
    int dir = 0;
    if (leftPressed)  dir -= 1;
    if (rightPressed) dir += 1;
    return dir;
}

int Input::getPaddleDirection() const
{
    const bool leftPressed =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left);

    const bool rightPressed =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right);

    return computePaddleDirection(leftPressed, rightPressed);
}