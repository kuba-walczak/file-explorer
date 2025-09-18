#include "Folder.h"
#include "../TextureManager.h"
#include "Layout.h"

Custom::Folder::Folder(const std::filesystem::path& absolutePath, const Layout& fileLayout) : absolutePath(absolutePath), sprite(textureManager.fileTexVec["FolderIcon"]), text(absolutePath, fileLayout) {
    sprite.setOrigin(sf::Vector2f(sprite.getGlobalBounds().size.x / 2, sprite.getGlobalBounds().size.y / 2));
    switch (fileLayout) {
        case Layout::LargeIcons: sprite.setScale({1, 1}); break;
        case Layout::Details: sprite.setScale({.3f, .3f}); break;
    }
}

void Custom::Folder::update(sf::RenderWindow& window) {
    window.draw(sprite);
    text.update(window);
}

void Custom::Folder::setPosition(const sf::Vector2f& position) {
    sprite.setPosition(position);
    text.setPositionRelativeToFolder(position);
}

void Custom::Folder::move(const sf::Vector2f& offset) {
    sprite.move(offset);
    text.move(offset);
}

sf::FloatRect Custom::Folder::customBounds() {
    sprite.scale(sf::Vector2f(1.f, 1.f));
    auto bounds = sprite.getGlobalBounds();
    sprite.scale(sf::Vector2f(1, 1));
    return bounds;
}