#include "Control.h"
#include <iostream>
#include <optional>

Control::Control(float width, float height)
    : winW(width),
      winH(height),
      menu(width, height),
      scoreBoard(width, height),
      endScreen(width, height)
{
    scoreBoard.loadFromFile("wyniki.txt");
}

void Control::run()
{
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(winW), static_cast<unsigned int>(winH)}), "Arkanoid");
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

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
                handleKey(keyPressed->scancode);
            }
        }

        if (currentState == AppState::Exiting)
        {
            window.close();
            break;
        }

        int paddleDir = 0;
        if (currentState == AppState::Playing)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Left))
            {
                paddleDir -= 1;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Right))
            {
                paddleDir += 1;
            }
        }

        update(dt, paddleDir);

        window.clear();
        draw(window);
        window.display();
    }
}

void Control::handleKey(sf::Keyboard::Scancode scancode)
{
    if (currentState == AppState::Menu)
    {
        if (scancode == sf::Keyboard::Scancode::Up || scancode == sf::Keyboard::Scancode::W)
        {
            menu.przesunG();
        }
        else if (scancode == sf::Keyboard::Scancode::Down || scancode == sf::Keyboard::Scancode::S)
        {
            menu.przesunD();
        }
        else if (scancode == sf::Keyboard::Scancode::Enter)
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
        else if (scancode == sf::Keyboard::Scancode::Escape)
        {
            currentState = AppState::Exiting;
        }
    }
    else if (currentState == AppState::GameEnd)
    {
        if (scancode == sf::Keyboard::Scancode::Enter)
        {
            endScreen.skip();
        }
        else if (scancode == sf::Keyboard::Scancode::Escape)
        {
            currentState = AppState::Menu;
        }
    }
    else if (currentState == AppState::Playing || currentState == AppState::Scores)
    {
        if (scancode == sf::Keyboard::Scancode::Escape)
        {
            currentState = AppState::Menu;
        }
        else if (currentState == AppState::Scores && scancode == sf::Keyboard::Scancode::R)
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
        else if (currentState == AppState::Playing && scancode == sf::Keyboard::Scancode::P)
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
        else if (currentState == AppState::Playing && scancode == sf::Keyboard::Scancode::F5)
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
        else if (currentState == AppState::Playing && scancode == sf::Keyboard::Scancode::Space)
        {
            game.togglePause();
        }
    }
}

void Control::update(sf::Time dt, int paddleDir)
{
    if (currentState == AppState::Playing)
    {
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
}

void Control::draw(sf::RenderTarget& target) const
{
    if (currentState == AppState::Menu)
        menu.draw(target);
    else if (currentState == AppState::Playing)
        game.render(target);
    else if (currentState == AppState::GameEnd)
        endScreen.draw(target);
    else if (currentState == AppState::Scores)
        scoreBoard.draw(target);
}