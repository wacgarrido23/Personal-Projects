#include "Board.h"
#include <fstream>
#include <iostream>
#include <string>
#include "Random.h"

Board::Board() {
    _debug = false;


    GenerateRandomBoard();

    int tileHeight = _tiles[0][0].GetHeight();
    int tileWidth = _tiles[0][0].GetWidth();

    _face.SetTexture("face_happy");
    _face.SetPosition(_columns * tileWidth / 2 - _face.GetWidth() / 2, _rows * tileHeight);
    _test3.SetTexture("test_3");
    _test3.SetPosition(_columns * tileWidth - _test3.GetWidth(), _face.Gety());
    _test2.SetTexture("test_2");
    _test2.SetPosition(_test3.Getx() - _test2.GetWidth(), _face.Gety());
    _test1.SetTexture("test_1");
    _test1.SetPosition(_test2.Getx() - _test1.GetWidth(), _face.Gety());
    _debut.SetTexture("debug");
    _debut.SetPosition(_test1.Getx() - _debut.GetWidth(), _face.Gety());
    _mineCounter.SetPosition(0, _face.Gety());
    _tileRevealed.SetTexture("tile_revealed");
    _mine.SetTexture("mine");
    _flag.SetTexture("flag");
}

void Board::Draw(GUI& gui) {

    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _columns; j++) {
            _tileRevealed.SetPosition(j * _tileRevealed.GetWidth(), i * _tileRevealed.GetHeight());
            gui.Draw(_tileRevealed);
        }
    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _columns; j++) {
            if (!_tiles[i][j].isEmpty())
                gui.Draw(_tiles[i][j]);
        }

    gui.Draw(_face);
    gui.Draw(_debut);
    gui.Draw(_test1);
    gui.Draw(_test2);
    gui.Draw(_test3);

    _mineCounter.Draw(gui, _mines - _flags);

    for (int i = 0; i < _rows; i++) {
        for (int j = 0; j < _columns; j++) {
            if (_tiles[i][j].IsFlagged()) {
                _flag.SetPosition(j * 32, i * 32);
                gui.Draw(_flag);
                if (_tiles[i][j].IsRevealed() && _tiles[i][j].IsMine()) {
                    _mine.SetPosition(j * 32, i * 32);
                    gui.Draw(_mine);
                }
            }
            if (_debug) {
                if (_tiles[i][j].IsMine()) {
                    _mine.SetPosition(j * 32, i * 32);
                    gui.Draw(_mine);
                }
            }
            if (_end) {
                if (_tiles[i][j].IsMine() && _tiles[i][j].IsRevealed()) {
                    _mine.SetPosition(j * 32, i * 32);
                    gui.Draw(_mine);
                }
            }
        }
    }
}

void Board::MouseClick(GUI& gui) {

    int mousePosX = gui.GetMousePosX();
    int mousePosY = gui.GetMousePosY();

    if (gui.LeftClick()) {
        if (_face.Contains(mousePosX, mousePosY)) {
            Reset();
            GenerateRandomBoard();
        }
        else if (_debut.Contains(mousePosX, mousePosY)) {
            if (!_end)
                _debug = !_debug;
        }
        else if (_test1.Contains(mousePosX, mousePosY))
            LoadBoard("testboard1");
        else if (_test2.Contains(mousePosX, mousePosY))
            LoadBoard("testboard2");
        else if (_test3.Contains(mousePosX, mousePosY))
            LoadBoard("testboard3");
        else if (!_end) {
            for (int i = 0; i < _rows; i++) {
                for (int j = 0; j < _columns; j++) {
                    if (_tiles[i][j].Contains(mousePosX, mousePosY)) {
                        if (!_tiles[i][j].IsFlagged()) {
                            _tiles[i][j].Reveal();
                            if (_tiles[i][j].isLose()) {
                                Loss();
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    else if (gui.RightClick()) {
        if (!_end) {
            for (int i = 0; i < _rows; i++) {
                for (int j = 0; j < _columns; j++) {
                    if (_tiles[i][j].Contains(mousePosX, mousePosY)) {
                        if (!_tiles[i][j].IsRevealed()) {
                            if (_tiles[i][j].IsFlagged())
                                _flags--;
                            else
                                _flags++;
                            _tiles[i][j].Flag();
                        }

                        else {
                            int adjacentFlags = _tiles[i][j].NumAdjacentFlags();
                            int adjacentMines = _tiles[i][j].NumAdjacentMines();
                            if (adjacentFlags == adjacentMines)
                                _tiles[i][j].RevealAdjacentTiles();
                        }
                    }
                }
            }
        }
    }

    if (_columns * _rows - NumRevealedTiles() == _mines)
        Win();
}

int Board::GetOverallHeight() {
    return _rows * _tiles[0][0].GetHeight() + _face.GetHeight();
}

int Board::GetOverallWidth() {
    return _columns * _tiles[0][0].GetWidth();
}

void Board::LoadConfigFile() {
    ifstream configFile("boards/config.cfg");
    if (configFile.is_open()) {
        string numColumns;
        getline(configFile, numColumns);
        _columns = stoi(numColumns);

        string numRows;
        getline(configFile, numRows);
        _rows = stoi(numRows);

        string numMines;
        getline(configFile, numMines);
        _mines = stoi(numMines);
    }
    configFile.close();
}

void Board::LoadBoard(string filename) {
    Reset();
    filename = "boards/" + filename + ".brd";
    ifstream boardFile(filename);
    string fileLine;
    _rows = 16; // All Test boards have 16 rows
    _tiles.resize(_rows);
    for (int i = 0; i < _rows; i++) {
        getline(boardFile, fileLine);
        for (int j = 0; j < _columns; j++) {
            char temp = fileLine[j];
            bool mineFlag;
            if (temp == '1') {
                mineFlag = true;
                _mines++;
            }
            else
                mineFlag = false;
            _tiles[i].emplace_back(j, i, mineFlag);
        }
    }
    LoadAdjacentTilesArray();
}

void Board::LoadAdjacentTilesArray() {
    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _columns; j++)
            if(!_tiles[i][j].IsMine())
                for (int k = i - 1; k <= i +1; k++)
                    if (k >= 0 && k < _rows)
                        for (int m = j - 1; m <= j + 1; m++)
                            if (m >= 0 && m < _columns)
                                    if (!(k == i && m == j))
                                        _tiles[i][j].AddAdjacentTile(&_tiles.at(k).at(m));
}

void Board::Reset() {
    _end = false;
    _mines = 0;
    _flags = 0;
    _tiles.clear();
    _face.SetTexture("face_happy");
}

void Board::GenerateRandomBoard() {
    LoadConfigFile();
    _tiles.resize(_rows);
    for (int i = 0; i < _rows; i++)
        for (int j = 0; j < _columns; j++)
            _tiles[i].emplace_back(j, i, false);

    int minesPlanted = 0;
    while (minesPlanted < _mines) {
        int randX = Random::GenerateInt(0, static_cast<int>(_columns) - 1);
        int randY = Random::GenerateInt(0, static_cast<int>(_rows) - 1);
        if (!_tiles[randY][randX].IsMine()) {
            _tiles[randY][randX].AddMine();
            minesPlanted++;
        }
    }
    LoadAdjacentTilesArray();
}

void Board::Loss() {
    _face.SetTexture("face_lose");
    for (int i = 0; i < _rows; i++) {
        for (int j = 0; j < _columns; j++) {
            if (_tiles[i][j].IsMine()) {
                _tiles[i][j].Reveal();
            }
        }
    }
    _end = true;
}

void Board::Win() {
    _face.SetTexture("face_win");
    for (int i = 0; i < _rows; i++) {
        for (int j = 0; j < _columns; j++) {
            if (_tiles[i][j].IsMine() && !_tiles[i][j].IsFlagged()) {
                _tiles[i][j].Flag();
                _flags++;
            }
        }
    }
    _end = true;
}

int Board::NumRevealedTiles() {
    int RevealedTileCount = 0;
    for (int i = 0; i < _rows; i++) {
        for (int j = 0; j < _columns; j++) {
            if (_tiles[i][j].IsRevealed())
                RevealedTileCount++;
        }
    }
    return RevealedTileCount;
}