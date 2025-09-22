#include "GUI.h"
#include <string>
#include "SFML/Graphics.hpp"
#include "TextureManager.h"

using namespace std;

GUI::GUI(int width, int height, string name) {
    _window.create(sf::VideoMode(width, height), name);
}

bool GUI::IsOpen() {
    if (_window.isOpen())
        return true;
    return false;
}

bool GUI::Event() {
    return _window.pollEvent(_event);
}

bool GUI::IsEventCloseWindow() {
    if (_event.type == sf::Event::Closed)
        return true;
    return false;
}

bool GUI::EventMouseClick() {
    if (_event.type == sf::Event::MouseButtonPressed) {
        auto clickLocation = sf::Mouse::getPosition(_window);
        _mousePosX = clickLocation.x;
        _mousePosY = clickLocation.y;
        _leftButton = sf::Mouse::isButtonPressed(sf::Mouse::Left);
        _rightButton = sf::Mouse::isButtonPressed(sf::Mouse::Right);
        return true;
    }
    return false;
}

bool GUI::LeftClick() {
    if (_leftButton)
        return true;
    return false;
}

bool GUI::RightClick() {
    if (_rightButton)
        return true;
    return false;
}

int GUI::GetMousePosX() {
    return _mousePosX;
}

int GUI::GetMousePosY() {
    return _mousePosY;
}

void GUI::Draw(Sprite& sprite) {
    _window.draw(sprite.GetSprite());
}

void GUI::Clear() {
    _window.clear();
}

void GUI::Display() {
    _window.display();
}

void GUI::Close() {
    _window.close();
    TextureManager::Clear();
}