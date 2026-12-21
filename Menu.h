#ifndef MENU_H
#define MENU_H

#include <string>
#include <vector>

class Menu {
private:
    std::vector<std::string> m_items;
    int m_selectedItem = 0;

public:
    Menu();

    void przesunG();
    void przesunD();

    int getSelectedItem() const { return m_selectedItem; }
    const std::vector<std::string>& getItems() const { return m_items; }
};

#endif