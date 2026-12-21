#include "Menu.h"

Menu::Menu()
    : m_items{"Nowa gra", "Wczytaj gre", "Najlepsze wyniki", "Wyjscie"}
{
}

void Menu::przesunG()
{
    if (m_items.empty()) return;
    const int count = static_cast<int>(m_items.size());
    m_selectedItem = (m_selectedItem - 1 + count) % count;
}

void Menu::przesunD()
{
    if (m_items.empty()) return;
    const int count = static_cast<int>(m_items.size());
    m_selectedItem = (m_selectedItem + 1) % count;
}