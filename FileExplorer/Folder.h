#pragma once
#include <SFML/Graphics.hpp>
#include "Text.h"

namespace Custom {
    struct Folder {

        Folder(const std::filesystem::path& absolutePath, const Layout& fileLayout);

        std::filesystem::path absolutePath;
        sf::Sprite sprite;
        Text text;

        void update(sf::RenderWindow& window);

        void setPosition(const sf::Vector2f& position);

        void move(const sf::Vector2f& offset);

        sf::FloatRect customBounds();

    };
}