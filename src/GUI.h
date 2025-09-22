#pragma once
#include <string>
#include "SFML/Graphics.hpp"
#include "Sprite.h"
using namespace std;

class GUI {
    sf::RenderWindow _window;
    sf::Event _event;
    bool _leftButton;
    bool _rightButton;
    int _mousePosX;
    int _mousePosY;

public:

    GUI(int width, int height, string name);

    bool IsOpen();
    bool Event();
    bool IsEventCloseWindow();
    bool EventMouseClick();

    bool LeftClick();
    bool RightClick();
    int GetMousePosX();
    int GetMousePosY();

    void Draw(Sprite& sprite);
    void Clear();
    void Display();
    void Close();
};