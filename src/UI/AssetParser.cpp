#include <iostream>

#include "UI/AssetParser.hpp"
#include <iostream>

namespace ui {

bool AssetParser::load() {
  std::string characterPath = assetsDir_ + "/characterObjects.png";
  if (!characterTexture_.loadFromFile(characterPath)) {
    std::cerr << "Failed to load texture: " << characterPath << "\n";
    return false;
  }

  std::string tiledPath = assetsDir_ + "/tiledObjects.png";
  if (!tiledTexture_.loadFromFile(tiledPath)) {
    std::cerr << "Failed to load texture: " << tiledPath << "\n";
    return false;
  }

  std::string staticAssetPath = assetsDir_ + "/staticObjects.png";
  if (!staticTexture_.loadFromFile(staticAssetPath)) {
    std::cerr << "Failed to load texture: " << staticAssetPath << "\n";
    return false;
  }
  // keep pixel art crisp
  characterTexture_.setSmooth(false);

  std::string textAssetPath = assetsDir_ + "/textObjects.png";
  if (!textTexture_.loadFromFile(textAssetPath)) {
    std::cerr << "Failed to load texture: " << textAssetPath << "\n";
    return false;
  }
  tiledTexture_.setSmooth(false);

  // Provided coordinates are top-left pixels in their respective sheets
  sf::IntRect babaRect(config::BABA_SPRITE_RECT_START.first,
                       config::BABA_SPRITE_RECT_START.second,
                       config::TILE_SIZE, config::TILE_SIZE);
  sf::IntRect wallRect(config::WALL_SPRITE_RECT_START.first,
                       config::WALL_SPRITE_RECT_START.second,
                       config::TILE_SIZE, config::TILE_SIZE);
  sf::IntRect lavaRect(config::LAVA_SPRITE_RECT_START.first,
                       config::LAVA_SPRITE_RECT_START.second,
                       config::TILE_SIZE, config::TILE_SIZE);
  sf::IntRect waterRect(config::WATER_SPRITE_RECT_START.first,
                        config::WATER_SPRITE_RECT_START.second,
                        config::TILE_SIZE, config::TILE_SIZE);
  wallSprite_.setScale(config::SCALE, config::SCALE);
  sf::IntRect flagRect(config::FLAG_SPRITE_RECT_START.first,
                       config::FLAG_SPRITE_RECT_START.second,
                       config::TILE_SIZE, config::TILE_SIZE);

  const float middle_Of_cell = config::TILE_SIZE / 2.f;
  wallSprite_.setTexture(tiledTexture_);
  wallSprite_.setTextureRect(wallRect);
  wallSprite_.setOrigin(middle_Of_cell, middle_Of_cell);
  lavaSprite_.setScale(config::SCALE, config::SCALE);

  lavaSprite_.setTexture(tiledTexture_);
  lavaSprite_.setTextureRect(lavaRect);
  lavaSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  waterSprite_.setScale(config::SCALE, config::SCALE);
  waterSprite_.setTexture(tiledTexture_);
  waterSprite_.setTextureRect(waterRect);
  waterSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  flagSprite_.setTexture(staticTexture_);
  flagSprite_.setScale(config::SCALE, config::SCALE);
  flagSprite_.setTextureRect(flagRect);
  flagSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  babaSprite_.setTexture(characterTexture_);
  babaSprite_.setTextureRect(babaRect);
  babaSprite_.setScale(config::SCALE, config::SCALE);
  babaSprite_.setOrigin(middle_Of_cell, middle_Of_cell);
  return true;
}

}  // namespace ui
