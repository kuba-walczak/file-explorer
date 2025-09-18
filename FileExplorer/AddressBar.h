#pragma once
#include <SFML/Graphics.hpp>
#include "Text.h"

struct AddressBar {

    AddressBar(const std::filesystem::path& absolutePath);

    sf::Sprite sprite;
    std::unique_ptr<Text> text;

    void update(sf::RenderWindow& window);

    void setPosition(const sf::Vector2f& position);

    void refresh(const std::filesystem::path& absolutePath);

};