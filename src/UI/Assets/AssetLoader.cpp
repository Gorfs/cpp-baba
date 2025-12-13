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
  sprites_.clear();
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
      int numDirections = def.isDirectional ? 4 : 1;
      int numAnimations = def.isAnimated ? 3 : 1;
      int totalSprites = numDirections * numAnimations;

      // Reserve space for all sprites of this entity
      sprites_[def.type].reserve(totalSprites);

      // [Dir0_Anim0, Dir0_Anim1, Dir0_Anim2, Dir0_Anim3, Dir1_Anim0, ...]
      for (int d = 0; d < numDirections; ++d) {
        for (int a = 0; a < numAnimations; ++a) {
          sf::Sprite sprite;

          int xOffset = def.spriteTopLeft.first +
                        (d * 3 ) * (constants::TILE_SIZE + 1);
          int yOffset = def.spriteTopLeft.second + (a * (constants::TILE_SIZE + 1));

          setupSprite(sprite, *texture, rectFromStart({xOffset, yOffset}));
          sprites_[def.type].push_back(sprite);
        }
      }
    }
  }

  return true;
}

sf::Sprite& AssetLoader::getSprite(constants::EntityType type,
                                   constants::Direction dir,
                                   int animationFrame) {
  int typeIdx = static_cast<int>(type);

  // Safety check
  if (typeIdx < 0 || typeIdx >= sprites_.size() || sprites_[typeIdx].empty()) {
    static sf::Sprite empty;
    return empty;
  }

  const auto* def = ui::findSpriteDefinition(type);
  if (!def) {
    return sprites_[typeIdx][0];
  }

  int dirIdx = 0;
  if (def->isDirectional) {
    // Map Direction enum to index (0-3)
    // Assuming enum order: Left, Right, Up, Down
    // But sprite sheet order is usually: Right, Up, Left, Down (or similar)
    // You specified: (RIGHT, anim0), (RIGHT, anim1)...
    // We need to map constants::Direction to 0, 1, 2, 3 based on sheet layout.
    // Let's assume standard Baba Is You sheet order: Right, Up, Left, Down
    switch (dir) {
      case constants::Direction::Right: dirIdx = 0; break;
      case constants::Direction::Up:    dirIdx = 1; break;
      case constants::Direction::Left:  dirIdx = 2; break;
      case constants::Direction::Down:  dirIdx = 3; break;
    }
  }

  int animIdx = 0;
  if (def->isAnimated) {
    animIdx = animationFrame % 4; // Ensure within bounds (0-3)
  }

  int numAnimations = def->isAnimated ? 4 : 1;
  int index = dirIdx * numAnimations + animIdx;

  if (index >= 0 && index < sprites_[typeIdx].size()) {
    return sprites_[typeIdx][index];
  }

  return sprites_[typeIdx][0];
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
