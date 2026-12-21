#ifndef APP_H
#define APP_H

#include "Control.h"
#include "Input.h"
#include "Renderer.h"

class App {
private:
    Control m_control;
    Input m_input;
    Renderer m_renderer;

    void processInput();
    void update(float dtSec);
    void render();

public:
    App(unsigned int width = 800, unsigned int height = 600);
    void run();
};

#endif