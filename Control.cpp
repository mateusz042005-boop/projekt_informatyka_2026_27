#include "Control.h"
#include <iostream>

Control::Control()
{
    scoreBoard.loadFromFile("wyniki.txt");
}

void Control::handleAction(InputAction action)
{
    if (currentState == AppState::Menu)
    {
        if (action == InputAction::MenuUp)
        {
            menu.przesunG();
        }
        else if (action == InputAction::MenuDown)
        {
            menu.przesunD();
        }
        else if (action == InputAction::Confirm)
        {
            int wybor = menu.getSelectedItem();
            if (wybor == 0)
            {
                game.reset();
                currentState = AppState::Playing;
            }
            else if (wybor == 1)
            {
                if (game.loadGame("zapis.txt"))
                {
                    currentState = AppState::Playing;
                    std::cout << "Gra wczytana!" << std::endl;
                }
                else
                {
                    std::cerr << "Blad: nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                }
            }
            else if (wybor == 2)
            {
                scoreBoard.loadFromFile("wyniki.txt");
                currentState = AppState::Scores;
            }
            else if (wybor == 3)
            {
                currentState = AppState::Exiting;
            }
        }
        else if (action == InputAction::Back)
        {
            currentState = AppState::Exiting;
        }
    }
    else if (currentState == AppState::GameEnd)
    {
        if (action == InputAction::Confirm)
        {
            endScreen.skip();
        }
        else if (action == InputAction::Back)
        {
            currentState = AppState::Menu;
        }
    }
    else if (currentState == AppState::Playing || currentState == AppState::Scores)
    {
        if (action == InputAction::Back)
        {
            currentState = AppState::Menu;
        }
        else if (currentState == AppState::Scores && action == InputAction::ResetScores)
        {
            scoreBoard.clear();
            if (scoreBoard.saveToFile("wyniki.txt"))
            {
                std::cout << "Tabela wynikow zresetowana!" << std::endl;
            }
            else
            {
                std::cerr << "Blad podczas resetowania pliku wyniki.txt!" << std::endl;
            }
        }
        else if (currentState == AppState::Playing && action == InputAction::Snapshot)
        {
            snapshot = game.createSnapshot();
            std::cout << "Zapisano stan gry w pamieci!\n"
                      << " Wynik: " << snapshot.getScore() << "\n"
                      << " Paletka: (" << snapshot.getPaddlePosition().x << ", "
                      << snapshot.getPaddlePosition().y << ")\n"
                      << " Pilka: (" << snapshot.getBallPosition().x << ", "
                      << snapshot.getBallPosition().y << ")\n"
                      << " Bloki: " << snapshot.getBlocks().size() << std::endl;
        }
        else if (currentState == AppState::Playing && action == InputAction::SaveGame)
        {
            if (game.saveGame("zapis.txt"))
            {
                std::cout << "Gra zapisana!" << std::endl;
            }
            else
            {
                std::cerr << "Blad zapisu gry do pliku!" << std::endl;
            }
        }
        else if (currentState == AppState::Playing && action == InputAction::Pause)
        {
            game.togglePause();
        }
    }
}

void Control::update(float dtSec, int paddleDir)
{
    if (currentState == AppState::Playing)
    {
        game.update(dtSec, paddleDir);

        if (game.isGameOver() || game.isVictory())
        {
            const int wynik = game.getWynik();
            if (wynik > 0)
            {
                scoreBoard.addScore(wynik);
                scoreBoard.saveToFile("wyniki.txt");
            }

            endScreen.show(game.isVictory(), wynik);
            currentState = AppState::GameEnd;
        }
    }
    else if (currentState == AppState::GameEnd)
    {
        endScreen.update(dtSec);
        if (endScreen.isFinished())
        {
            currentState = AppState::Scores;
        }
    }
}