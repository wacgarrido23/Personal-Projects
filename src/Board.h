#pragma once
#include <vector>
#include "Tile.h"
#include "MineCounter.h"
#include "Sprite.h"
#include "GUI.h"
using namespace std;

class Board {
    Sprite _mine;
    Sprite _flag;
    Sprite _tileRevealed;
    Sprite _face;
    Sprite _debut;
    Sprite _test1;
    Sprite _test2;
    Sprite _test3;
    int _columns;
    int _rows;
    int _mines;
    int _flags;
    vector<vector<Tile>> _tiles;
    MineCounter _mineCounter;
    bool _debug;
    bool _end;

    void LoadConfigFile();
    void LoadBoard(string fileName);
    void LoadAdjacentTilesArray();
    void Reset();
    void GenerateRandomBoard();
    void Loss();
    void Win();
    int NumRevealedTiles();


public:

    Board();
    void Draw(GUI& gui);
    void MouseClick(GUI& gui);
    int GetOverallHeight();
    int GetOverallWidth();



};