#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include "Menu.h"
#include "Game.h"

enum class GameState { Menu, Playing, Scores, Exiting };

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
    Game game; // Załaduje bloki, paletkę itp.
    GameState currentState = GameState::Menu;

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
                if (currentState == GameState::Menu)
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
                        currentState = GameState::Playing;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                    {
                        std::cout << "Najlepsze wyniki..." << std::endl;
                        currentState = GameState::Scores;
                    }
                    else if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                    {
                        std::cout << "Koniec gry..." << std::endl;
                        currentState = GameState::Exiting;
                    }
                }
                else if (currentState == GameState::Playing || currentState == GameState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Exiting)
        {
            myDelay(250);
            window.close();
        }

        if (currentState == GameState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                currentState = GameState::Exiting;
            }
        }

        window.clear();
        if (currentState == GameState::Menu)
            menu.draw(window);
        else if (currentState == GameState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}