#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <vector>

class Menu
{
private:
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    int m_selectedItem = 0;

    void aktualizujWyglad();

public:
    Menu(float width, float height);

    void przesunG();
    void przesunD();
    int getSelectedItem() const { return m_selectedItem; }
    void draw(sf::RenderTarget& target) const;
};

#endif