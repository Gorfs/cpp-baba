#include "UI/AssetLoader.hpp"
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

  loadSingleTexture("/grassBackground.png", grassBackgroundImage_);
  loadSingleTexture("/sandBackground.png", sandBackgroundImage_);
  characterTexture_.setSmooth(false);
  tiledTexture_.setSmooth(false);
  return true;
}

bool AssetLoader::loadAssets() {
  // Ensure vector is large enough for all entity types
  sprites_.resize(static_cast<int>(constants::EntityType::TEXT_DEFEAT) + 1);
  
  if (!loadTextures()) return false;

  setupSprite(sprites_[constants::EntityType::BABA], characterTexture_, rectFromStart(constants::BABA_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::WALL], tiledTexture_, rectFromStart(constants::WALL_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::LAVA], tiledTexture_, rectFromStart(constants::LAVA_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::WATER], tiledTexture_, rectFromStart(constants::WATER_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::FLAG], tiledTexture_, rectFromStart(constants::FLAG_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_IS], textTexture_, rectFromStart(constants::TEXT_IS_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_PUSH], textTexture_, rectFromStart(constants::TEXT_PUSH_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_WALL], tiledTexture_, rectFromStart(constants::TEXT_WALL_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_STOP], textTexture_, rectFromStart(constants::TEXT_STOP_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_BABA], characterTexture_, rectFromStart(constants::TEXT_BABA_SPRITE_RECT_START));
  setupSprite(sprites_[constants::EntityType::TEXT_YOU], textTexture_, rectFromStart(constants::TEXT_YOU_SPRITE_RECT_START));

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
