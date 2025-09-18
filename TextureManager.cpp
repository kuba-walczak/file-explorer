#include "TextureManager.h"

TextureManager textureManager;

TextureManager::TextureManager() {

    fileExplorerTexMap["AddressBarBackground"] = sf::Texture("..\\Files\\Placeholders\\placeholder50.png");

    fileTexVec["FolderIcon"] = sf::Texture("..\\Files\\Placeholders\\placeholder100.png");
    fileTexVec["CustomFont"] = sf::Texture("..\\Files\\CustomFont.png");

}