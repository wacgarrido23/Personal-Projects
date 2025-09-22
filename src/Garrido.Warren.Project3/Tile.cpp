#include "Tile.h"
#include <iostream>
#include <string>
using namespace std;

Tile::Tile(int x, int y, bool isMine) {
    SetTexture("tile_hidden");
    SetPosition(GetWidth() * x, GetHeight() * y);
    _isRevealed = false;
    _isFlagged = false;
    _isEmpty = false;
    _isMine = isMine;
}

void Tile::AddMine() {
    _isMine = true;
}

void Tile::Flag() {
    _isFlagged =!_isFlagged;
}

void Tile::AddAdjacentTile(Tile* adjacentTile) {
    _adjacentTiles.push_back(adjacentTile);
}

int Tile::NumAdjacentMines() {
    int count = 0;
    for (int i = 0; i < _adjacentTiles.size(); i++) {
        if (_adjacentTiles[i]->_isMine) {
            count++;
        }
    }
    return count;
}

int Tile::NumAdjacentFlags() {
    int count = 0;
    for (int i = 0; i < _adjacentTiles.size(); i++) {
        if (_adjacentTiles[i]->_isFlagged) {
            count++;
        }
    }
    return count;
}

bool Tile::IsFlagged() {
    return _isFlagged;
}

bool Tile::IsMine() {
    return _isMine;
}

bool Tile::IsRevealed() {
    return _isRevealed;
}

bool Tile::isEmpty() {
    return _isEmpty;
}


bool Tile::isLose() {
    if (_isMine) {
        _isEmpty = true;
        return true;
    }
    else {
        return false;
    }
}

void Tile::Reveal() {
    _isRevealed = true;

    unsigned int adjMines = NumAdjacentMines();
    if (adjMines > 0) {
        string fileName = "number_";
        fileName.append(to_string(adjMines));
        SetTexture(fileName);
    }
    else {
        _isEmpty = true;
        for (unsigned int i = 0; i < _adjacentTiles.size(); i++) {
            if(!_adjacentTiles[i]->_isRevealed && !_adjacentTiles[i]->_isFlagged)
                _adjacentTiles[i]->Reveal();
        }
    }
}

void Tile::RevealAdjacentTiles() {
    for (int i = 0; i < _adjacentTiles.size(); i++) {
        if (!_adjacentTiles[i]->IsFlagged())
            _adjacentTiles[i]->Reveal();
    }
}