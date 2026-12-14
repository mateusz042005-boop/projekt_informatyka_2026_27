#ifndef CONTROL_H
#define CONTROL_H

#include <SFML/Graphics.hpp>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"
#include "ScoreBoard.h"
#include "EndScreen.h"

enum class AppState { Menu, Playing, GameEnd, Scores, Exiting };

class Control {
private:
    float winW;
    float winH;
    Menu menu;
    Game game;
    ScoreBoard scoreBoard;
    EndScreen endScreen;
    AppState currentState = AppState::Menu;
    GameState snapshot;

public:
    Control(float width, float height);

    void run();
    void handleKey(sf::Keyboard::Scancode scancode);
    void update(sf::Time dt, int paddleDir = 0);
    void draw(sf::RenderTarget& target) const;

    AppState getState() const { return currentState; }
    const Menu& getMenu() const { return menu; }
    const Game& getGame() const { return game; }
};

#endif