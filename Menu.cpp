#include "Menu.h"
#include <array>
#include <iostream>
#include <string>

Menu::Menu(float width, float height)
{
    if (!m_font.openFromFile("arial.ttf"))
    {
        if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        {
            std::cerr << "Blad ladowania czcionki arial.ttf!" << std::endl;
            return;
        }
    }

    const std::array<std::string, 4> opcje = {
        "Nowa gra",
        "Wczytaj gre",
        "Najlepsze wyniki",
        "Wyjscie"
    };

    m_items.reserve(opcje.size());
    const float stepY = height / static_cast<float>(opcje.size() + 1);

    for (std::size_t i = 0; i < opcje.size(); ++i)
    {
        m_items.emplace_back(m_font, opcje[i]);
        m_items.back().setPosition({width / 3.f, stepY * static_cast<float>(i + 1)});
    }

    aktualizujWyglad();
}

void Menu::aktualizujWyglad()
{
    for (std::size_t i = 0; i < m_items.size(); ++i)
    {
        if (static_cast<int>(i) == m_selectedItem)
        {
            m_items[i].setFillColor(sf::Color::Cyan);
            m_items[i].setStyle(sf::Text::Bold);
        }
        else
        {
            m_items[i].setFillColor(sf::Color::White);
            m_items[i].setStyle(sf::Text::Regular);
        }
    }
}

void Menu::draw(sf::RenderTarget& target) const
{
    for (const auto& item : m_items)
    {
        target.draw(item);
    }
}

void Menu::przesunG()
{
    if (m_items.empty()) return;

    const int count = static_cast<int>(m_items.size());
    m_selectedItem = (m_selectedItem - 1 + count) % count;
    aktualizujWyglad();
}

void Menu::przesunD()
{
    if (m_items.empty()) return;

    const int count = static_cast<int>(m_items.size());
    m_selectedItem = (m_selectedItem + 1) % count;
    aktualizujWyglad();
}