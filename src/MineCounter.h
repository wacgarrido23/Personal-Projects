#pragma once
#include "GUI.h"
#include "Sprite.h"

class MineCounter {
    Sprite _onesDigit;
    Sprite _tensDigit;
    Sprite _hundredsDigit;
    const int _width = 21;

public:
    MineCounter();
    void SetPosition(int x, int y);
    void Update(int mineCount);
    void Draw(GUI& gui, int mineCount);
};