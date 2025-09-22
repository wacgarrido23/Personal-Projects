#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
using namespace std;

class TextureManager {
    // static == one and only one of these in memory, ever
    static unordered_map<string, sf::Texture> textures;
    static void LoadTexture(string textureName);

public:
    static sf::Texture& GetTexture(string textureName);
    static void Clear(); // since we're not gonna have an instance of the texture manager class, there would be no automatic destructor. So we need to create our own
};