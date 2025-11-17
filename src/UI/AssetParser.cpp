#include "UI/AssetParser.hpp"
#include "Utils/Constants.hpp"
#include "Utils/Logger.hpp"
#include <stdexcept>
#include <string>

namespace ui {

const bool AssetParser::loadSingleTexture(const char *fileName,
                                          sf::Texture textureToLoad) {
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

const bool AssetParser::loadTextures() {
  loadSingleTexture("/characterObjects.png", characterTexture_);
  loadSingleTexture("/tiledObjects.png", tiledTexture_);
  loadSingleTexture("/staticObjects.png", staticTexture_);
  loadSingleTexture("/textObjects.png", textTexture_);

  std::string tiledPath = assetsDir_ + "/tiledObjects.png";
  if (!tiledTexture_.loadFromFile(tiledPath)) {
    utils::log(utils::LogLevel::ERROR,
               "Failed to load texture: tiledObjects.png");
    return false;
  }

  std::string staticAssetPath = assetsDir_ + "/staticObjects.png";
  if (!staticTexture_.loadFromFile(staticAssetPath)) {
    utils::log(utils::LogLevel::ERROR,
               "Failed to load texture: staticObjects.png");
    return false;
  }
  characterTexture_.setSmooth(false);

  std::string textAssetPath = assetsDir_ + "/textObjects.png";
  if (!textTexture_.loadFromFile(textAssetPath)) {
    utils::log(utils::LogLevel::ERROR,
               "Failed to load texture: textObjects.png");
    return false;
  }
  tiledTexture_.setSmooth(false);
  return true;
}

bool AssetParser::loadAssets() {
  std::string characterPath = assetsDir_ + "/characterObjects.png";
  if (!characterTexture_.loadFromFile(characterPath)) {
    utils::log(utils::LogLevel::ERROR, "Failed to load texture : ");
    return false;
  }

  std::string tiledPath = assetsDir_ + "/tiledObjects.png";
  if (!tiledTexture_.loadFromFile(tiledPath)) {
    log(utils::LogLevel::ERROR, "Failed to load texture : ");
    return false;
  }

  std::string staticAssetPath = assetsDir_ + "/staticObjects.png";
  if (!staticTexture_.loadFromFile(staticAssetPath)) {
    log(utils::LogLevel::ERROR, "Failed to load texture : ");
    return false;
  }
  // keep pixel art crisp
  loadTextures();
  characterTexture_.setSmooth(false);

  std::string textAssetPath = assetsDir_ + "/textObjects.png";
  if (!textTexture_.loadFromFile(textAssetPath)) {
    log(utils::LogLevel::ERROR, "Failed to load texture : ");
    return false;
  }
  tiledTexture_.setSmooth(false);

  // Provided coordinates are top-left pixels in their respective sheets
  const sf::IntRect babaRect = rectFromStart(constants::BABA_SPRITE_RECT_START);
  const sf::IntRect wallRect = rectFromStart(constants::WALL_SPRITE_RECT_START);
  const sf::IntRect lavaRect = rectFromStart(constants::LAVA_SPRITE_RECT_START);
  const sf::IntRect waterRect =
      rectFromStart(constants::WATER_SPRITE_RECT_START);
  const sf::IntRect flagRect = rectFromStart(constants::FLAG_SPRITE_RECT_START);

  setupSprite(babaSprite_, characterTexture_, babaRect);
  setupSprite(wallSprite_, tiledTexture_, wallRect);
  setupSprite(lavaSprite_, tiledTexture_, lavaRect);
  setupSprite(waterSprite_, tiledTexture_, waterRect);
  setupSprite(flagSprite_, staticTexture_, flagRect);
  return true;
}

sf::IntRect AssetParser::rectFromStart(const std::pair<int, int> &start) const {
  return sf::IntRect(start.first, start.second, constants::TILE_SIZE,
                     constants::TILE_SIZE);
}

void AssetParser::setupSprite(sf::Sprite &sprite, sf::Texture &texture,
                              const sf::IntRect &rect) const {
  const float middle_Of_cell = constants::TILE_SIZE / 2.f;
  sprite.setTexture(texture);
  sprite.setTextureRect(rect);
  sprite.setScale(constants::SCALE, constants::SCALE);
  sprite.setOrigin(middle_Of_cell, middle_Of_cell);

} // namespace ui
} // namespace ui
