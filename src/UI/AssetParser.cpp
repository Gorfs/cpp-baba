#include "UI/AssetParser.hpp"

#include <filesystem>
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

  // Provided coordinates are top-left pixels on tiledObjects.png

  sf::IntRect babaRect(26, 1, TILE_SIZE, TILE_SIZE);
  sf::IntRect wallRect(476, 2273, TILE_SIZE, TILE_SIZE);
  sf::IntRect lavaRect(476, 2123, TILE_SIZE, TILE_SIZE);
  sf::IntRect waterRect(476, 1576, TILE_SIZE, TILE_SIZE);
  wallSprite_.setScale(SCALE, SCALE);
  sf::IntRect flagRect(101, 226, TILE_SIZE, TILE_SIZE);

  wallSprite_.setTexture(tiledTexture_);
  wallSprite_.setTextureRect(wallRect);
  wallSprite_.setOrigin(middle_Of_cell, middle_Of_cell);
  lavaSprite_.setScale(SCALE, SCALE);

  lavaSprite_.setTexture(tiledTexture_);
  lavaSprite_.setTextureRect(lavaRect);
  lavaSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  waterSprite_.setScale(SCALE, SCALE);
  waterSprite_.setTexture(tiledTexture_);
  waterSprite_.setTextureRect(waterRect);
  waterSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  flagSprite_.setTexture(staticTexture_);
  flagSprite_.setScale(SCALE, SCALE);
  flagSprite_.setTextureRect(flagRect);
  flagSprite_.setOrigin(middle_Of_cell, middle_Of_cell);

  babaSprite_.setTexture(characterTexture_);
  babaSprite_.setTextureRect(babaRect);
  babaSprite_.setScale(SCALE, SCALE);
  babaSprite_.setOrigin(middle_Of_cell, middle_Of_cell);
  return true;
}

}  // namespace ui
