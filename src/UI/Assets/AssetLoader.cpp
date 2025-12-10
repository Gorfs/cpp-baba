#include "UI/Assets/AssetLoader.hpp"
#include "UI/Assets/SpriteRegistry.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Logger.hpp"
#include <stdexcept>
#include <string>

namespace ui {

const bool AssetLoader::loadSingleTexture(const char *fileName,
                                          sf::Texture &textureToLoad) {
  const std::string path = assetsDir_ + fileName;
  if (!textureToLoad.loadFromFile(path)) {
    // creating eror message
    char err_msg[100];
    std::snprintf(&err_msg[0], 40, "%s, %s", "file not found", fileName);
    utils::log(utils::LogLevel::ERROR, err_msg);
    throw std::runtime_error(err_msg);
  }
  return true;
}

const bool AssetLoader::loadTextures() {
  loadSingleTexture("/characterObjects.png", characterTexture_);
  loadSingleTexture("/tiledObjects.png", tiledTexture_);
  loadSingleTexture("/staticObjects.png", staticTexture_);
  loadSingleTexture("/textObjects.png", textTexture_);
  loadSingleTexture("/objects.png", objectsTexture_);

  loadSingleTexture("/grassBackground.png", grassBackgroundImage_);
  loadSingleTexture("/sandBackground.png", sandBackgroundImage_);
  characterTexture_.setSmooth(false);
  tiledTexture_.setSmooth(false);
  return true;
}

bool AssetLoader::loadAssets() {
  // Ensure vector is large enough for all entity types
  sprites_.resize(static_cast<int>(constants::EntityType::ENTITY_NONE) + 1);

  if (!loadTextures()) return false;

  for (const ui::SpriteDefinition& def : ui::getSpriteDefinitions()) {
    sf::Texture* texture = nullptr;
    switch (def.textureGroup) {
      case TextureGroup::Characters:
        texture = &characterTexture_;
        break;
      case TextureGroup::Tiled:
        texture = &tiledTexture_;
        break;
      case TextureGroup::Static:
        texture = &staticTexture_;
        break;
      case TextureGroup::objects:
        texture = &objectsTexture_;
        break;
      case TextureGroup::Text:
        texture = &textTexture_;
        break;
    }

    if (texture) {
      setupSprite(sprites_[def.type], *texture, rectFromStart(def.spriteTopLeft));
    }
  }

  return true;
}

sf::IntRect AssetLoader::rectFromStart(const std::pair<int, int> &start) const {
  return sf::IntRect(start.first, start.second, constants::TILE_SIZE,
                     constants::TILE_SIZE);
}

void AssetLoader::setupSprite(sf::Sprite &sprite, sf::Texture &texture,
                              const sf::IntRect &rect) const {
  const float middle_Of_cell = constants::TILE_SIZE / 2.f;
  sprite.setTexture(texture);
  sprite.setTextureRect(rect);
  sprite.setScale(constants::SCALE, constants::SCALE);
  sprite.setOrigin(middle_Of_cell, middle_Of_cell);
}

} // namespace ui
