#ifndef INPUT_H
#define INPUT_H

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/WindowBase.hpp>
#include <vector>
#include "Types.h"

class Input {
public:
    std::vector<InputAction> pollActions(sf::WindowBase& window, bool& windowClosed) const;
    InputAction mapScancode(sf::Keyboard::Scancode scancode) const;

    int getPaddleDirection() const;
    int computePaddleDirection(bool leftPressed, bool rightPressed) const;
};

#endif