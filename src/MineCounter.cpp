#include "MineCounter.h"
using namespace std;

MineCounter::MineCounter() {
    _hundredsDigit.SetTexture("digits");
    _tensDigit.SetTexture("digits");
    _onesDigit.SetTexture("digits");
}

void MineCounter::SetPosition(int x, int y) {
    _hundredsDigit.SetPosition(x + _width, y);
    _tensDigit.SetPosition(_hundredsDigit.Getx() + _width, y);
    _onesDigit.SetPosition(_tensDigit.Getx() + _width, y);
}

void MineCounter::Update(int mineCount) {
    bool negative = false;
    if (mineCount < 0) {
        negative = true;
        mineCount *= -1;
    }
    int ones = mineCount % 10;
    mineCount /= 10;
    int tens = mineCount % 10;
    mineCount /= 10;
    int hundreds = mineCount % 10;

    if (negative) {
        _hundredsDigit.MaskTexture(_width * 10, 0, _width, _hundredsDigit.GetHeight());
    } else {
        _hundredsDigit.MaskTexture(hundreds * _width, 0, _width, _hundredsDigit.GetHeight());
    }
    _tensDigit.MaskTexture(tens * _width, 0, _width, _hundredsDigit.GetHeight());
    _onesDigit.MaskTexture(ones * _width, 0, _width, _hundredsDigit.GetHeight());
}


void MineCounter::Draw(GUI& gui, int count) {
    Update(count);
    gui.Draw(_hundredsDigit);
    gui.Draw(_tensDigit);
    gui.Draw(_onesDigit);
}