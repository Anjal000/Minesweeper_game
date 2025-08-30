#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>

class TextureManager {
private:
    static std::unordered_map<std::string, sf::Texture> textures;

public:
    static sf::Texture& GetTexture(const std::string& name) {
        if (textures.find(name) == textures.end()) {
            sf::Texture texture;
            if (!texture.loadFromFile("C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\images\\" + name + ".png")) {
                throw std::runtime_error("Failed to load texture: " + name);
            }
            textures[name] = texture;
        }
        return textures[name];
    }

    static void Clear() {
        textures.clear();
    }
};

// Define the static member
std::unordered_map<std::string, sf::Texture> TextureManager::textures;

