#ifndef UI_ASSET_PARSER_HPP
#define UI_ASSET_PARSER_HPP

#include <SFML/Graphics.hpp>
#include <string>

#include "Config/Constants.hpp"

namespace ui {

class AssetParser {
 public:
  explicit AssetParser(std::string assetsDir = "assets")
      : assetsDir_(std::move(assetsDir)) {}

  // load all Sprites
  bool load();

  const sf::Sprite& getBabaSprite() const { return babaSprite_; }
  const sf::Sprite& getWallSprite() const { return wallSprite_; }
  const sf::Sprite& getLavaSprite() const { return lavaSprite_; }
  const sf::Sprite& getWaterSprite() const { return waterSprite_; }
  const sf::Sprite& getFlagSprite() const { return flagSprite_; }

 private:
  std::string assetsDir_;
  sf::Texture characterTexture_;  // holds characterObjects.png
  sf::Texture tiledTexture_;      // holds tiledObjects.png
  sf::Texture staticTexture_;     // holds tiledObjects.png
  sf::Texture textTexture_;       // holds tiledObjects.png

  sf::Sprite babaSprite_;
  sf::Sprite wallSprite_;
  sf::Sprite lavaSprite_;
  sf::Sprite waterSprite_;
  sf::Sprite flagSprite_;
};

}  // namespace ui

#endif  // UI_ASSET_PARSER_HPP
