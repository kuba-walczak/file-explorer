#include "AddressBar.h"
#include "Layout.h"
#include "../TextureManager.h"

AddressBar::AddressBar(const std::filesystem::path& absolutePath) : sprite(textureManager.fileExplorerTexMap["AddressBarBackground"]), text(std::make_unique<Text>(absolutePath, Layout::AddressBar)) {}

void AddressBar::update(sf::RenderWindow& window) {
    //window.draw(sprite);
    text->update(window);
}

void AddressBar::setPosition(const sf::Vector2f& position) {
    sprite.setPosition(position);
    text->sprite.setPosition(position);
}

void AddressBar::refresh(const std::filesystem::path& absolutePath) {
    auto textPosition = text->sprite.getPosition();
    text = std::make_unique<Text>(absolutePath, Layout::AddressBar);
    text->sprite.setPosition(textPosition);
}