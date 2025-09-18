#pragma once
#include "SFML/Graphics.hpp"
#include "Layout.h"

struct Text {

    explicit Text(const std::filesystem::path& absolutePath, const Layout& fileLayout);

    //ADJUSTABLE
    const int LINE_CHARACTER_LIMIT = 10;
    const sf::Vector2f CHARACTER_SPACING = {12, 20};

    std::filesystem::path absolutePath;
    Layout fileLayout;
    int tileSize;
    sf::Sprite charSprite;
    sf::RenderTexture renderTexture;
    sf::Sprite sprite;

    void update(sf::RenderWindow& window);

    sf::IntRect charToTextureRect(const char& chr);

    std::vector<std::string> wrapString(std::string string);

    void setPositionRelativeToFolder(const sf::Vector2f& position);

    void move(const sf::Vector2f& offset);

};