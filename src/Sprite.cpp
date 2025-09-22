#include "Sprite.h"
#include "TextureManager.h"
#include <iostream>
#include <string>
using namespace std;

Sprite::Sprite() {}

void Sprite::SetTexture(string image) {
    _sprite.setTexture(TextureManager::GetTexture(image));
    _width = _sprite.getLocalBounds().getSize().x;
    _height = _sprite.getLocalBounds().getSize().y;
}

void Sprite::SetPosition(int x, int y) {
    _x = x;
    _y = y;
    _sprite.setPosition(_x, _y);
}

int Sprite::Getx() {
    return _x;
}

int Sprite::Gety() {
    return _y;
}

int Sprite::GetWidth() {
    return _width;
}

int Sprite::GetHeight() {
    return _height;
}

sf::Sprite& Sprite::GetSprite() {
    return _sprite;
}

void Sprite::MaskTexture(int x, int y, int maskWidth, int maskHeight) {
    _sprite.setTextureRect(sf::IntRect(x, y, maskWidth, maskHeight));
}

bool Sprite::Contains(int x, int y) {
    if (_sprite.getGlobalBounds().contains(x, y))
        return true;
    return false;
}

