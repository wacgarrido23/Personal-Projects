#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Sprite.h"
using namespace std;

class Tile : public Sprite {

    bool _isFlagged;
    bool _isMine;
    bool _isRevealed;
    bool _isEmpty;

    vector<Tile*> _adjacentTiles;

public:
    Tile(int x, int y, bool isMine = false);

    bool IsFlagged();
    bool IsMine();
    bool IsRevealed();
    bool isEmpty();
    bool isLose();

    int NumAdjacentMines();
    int NumAdjacentFlags();

    void AddMine();
    void Flag();
    void AddAdjacentTile(Tile* adjacentTile);
    void Reveal();
    void RevealAdjacentTiles();
};