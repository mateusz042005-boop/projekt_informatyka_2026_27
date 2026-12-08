#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

void myDelay(int opoznienie)
{
    sf::Clock zegar;
    sf::Time czas;
    while (1)
    {
        czas = zegar.getElapsedTime();
        if (czas.asMilliseconds() > opoznienie)
        {
            zegar.restart();
            break;
        }
    }
}

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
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
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        myDelay(250);
                        menu.przesunG();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        myDelay(250);
                        menu.przesunD();
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
                    {
                        currentState = AppState::Playing;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                    {
                        GameState loadedState;
                        if (loadedState.loadFromFile("zapis.txt"))
                        {
                            const sf::Vector2f blockSize((800.f - 5.f * 2.f) / 6.f, 25.f);
                            loadedState.apply(game.getPaletka(), game.getPilka(), game.getBloki(), blockSize);
                            currentState = AppState::Playing;
                            std::cout << "Gra wczytana!" << std::endl;
                        }
                        else
                        {
                            std::cerr << "Blad: nie udalo sie wczytac pliku zapis.txt!" << std::endl;
                        }
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                    {
                        std::cout << "Najlepsze wyniki..." << std::endl;
                        currentState = AppState::Scores;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3)
                    {
                        std::cout << "Koniec gry..." << std::endl;
                        currentState = AppState::Exiting;
                    }
                }
                else if (currentState == AppState::Playing || currentState == AppState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    else if (currentState == AppState::Playing && keyPressed->scancode == sf::Keyboard::Scancode::P)
                    {
                        snapshot.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        std::cout << "Zapisano stan gry w pamieci!\n"
                                  << " Paletka: (" << snapshot.getPaddlePosition().x << ", " << snapshot.getPaddlePosition().y << ")\n"
                                  << " Pilka: (" << snapshot.getBallPosition().x << ", " << snapshot.getBallPosition().y << ")\n"
                                  << " Bloki: " << snapshot.getBlocks().size() << std::endl;
                    }
                    else if (currentState == AppState::Playing && keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (state.saveToFile("zapis.txt"))
                        {
                            std::cout << "Gra zapisana!" << std::endl;
                        }
                        else
                        {
                            std::cerr << "Blad zapisu gry do pliku!" << std::endl;
                        }
                    }
                }
            }
        }

        if (currentState == AppState::Exiting)
        {
            myDelay(250);
            window.close();
        }

        if (currentState == AppState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                currentState = AppState::Exiting;
            }
        }

        window.clear();
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}