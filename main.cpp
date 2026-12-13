#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"
#include "ScoreBoard.h"
#include "EndScreen.h"

enum class AppState { Menu, Playing, GameEnd, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    const float winW = static_cast<float>(window.getSize().x);
    const float winH = static_cast<float>(window.getSize().y);

    Menu menu(winW, winH);
    Game game;
    ScoreBoard scoreBoard(winW, winH);
    EndScreen endScreen(winW, winH);

    AppState currentState = AppState::Menu;
    GameState snapshot;

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up || keyPressed->scancode == sf::Keyboard::Scancode::W)
                    {
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down || keyPressed->scancode == sf::Keyboard::Scancode::S)
                    {
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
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
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Exiting;
                    }
                }
                else if (currentState == AppState::GameEnd)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter)
                    {
                        endScreen.skip();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                }
                else if (currentState == AppState::Playing || currentState == AppState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    else if (currentState == AppState::Scores &&
                            keyPressed->scancode == sf::Keyboard::Scancode::R)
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
                    else if (currentState == AppState::Playing && keyPressed->scancode == sf::Keyboard::Scancode::P)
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
                    else if (currentState == AppState::Playing && keyPressed->scancode == sf::Keyboard::Scancode::F5)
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
                    else if (currentState == AppState::Playing && keyPressed->scancode == sf::Keyboard::Scancode::Space)
                    {
                        game.togglePause();
                    }
                }
            }
        }

        if (currentState == AppState::Exiting)
        {
            window.close();
        }

        if (currentState == AppState::Playing)
        {
            int paddleDir = 0;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            {
                paddleDir -= 1;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            {
                paddleDir += 1;
            }

            game.update(dt, paddleDir);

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
            endScreen.update(dt);
            if (endScreen.isFinished())
            {
                currentState = AppState::Scores;
            }
        }

        window.clear();
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        else if (currentState == AppState::GameEnd)
            endScreen.draw(window);
        else if (currentState == AppState::Scores)
            scoreBoard.draw(window);
        window.display();
    }

    return 0;
}