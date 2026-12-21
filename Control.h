#ifndef CONTROL_H
#define CONTROL_H

#include "EndScreen.h"
#include "Game.h"
#include "GameState.h"
#include "Menu.h"
#include "ScoreBoard.h"
#include "Types.h"

enum class AppState { Menu, Playing, GameEnd, Scores, Exiting };

class Control {
private:
    Menu menu;
    Game game;
    ScoreBoard scoreBoard;
    EndScreen endScreen;
    AppState currentState = AppState::Menu;
    GameState snapshot;

public:
    Control();

    void handleAction(InputAction action);
    void update(float dtSec, int paddleDir = 0);

    bool isExiting() const { return currentState == AppState::Exiting; }
    AppState getState() const { return currentState; }
    const Menu& getMenu() const { return menu; }
    const Game& getGame() const { return game; }
    const ScoreBoard& getScoreBoard() const { return scoreBoard; }
    const EndScreen& getEndScreen() const { return endScreen; }
};

#endif