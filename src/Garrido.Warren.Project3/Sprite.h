#pragma once
#include "SFML/Graphics.hpp"
#include <iostream>
#include <string>
using namespace std;

class Sprite {

    sf::Sprite _sprite;
    int _x;
    int _y;
    int _width;
    int _height;

public:
    Sprite();

    void SetTexture(string textureName);
    void SetPosition(int x, int y);

    int Getx();
    int Gety();
    int GetWidth();
    int GetHeight();
    sf::Sprite& GetSprite();

    void MaskTexture(int x, int y, int maskWidth, int maskHeight);
    bool Contains(int x, int y);

};