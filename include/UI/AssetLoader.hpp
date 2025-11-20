#ifndef UI_ASSET_PARSER_HPP
#define UI_ASSET_PARSER_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <utility>

namespace ui {

class AssetLoader {
public:
  explicit AssetLoader(std::string assetsDir = "assets")
      : assetsDir_(std::move(assetsDir)) {}

  // load all Sprites
  bool loadAssets();

  const sf::Sprite &getBabaSprite() const { return babaSprite_; }
  const sf::Sprite &getWallSprite() const { return wallSprite_; }
  const sf::Sprite &getLavaSprite() const { return lavaSprite_; }
  const sf::Sprite &getWaterSprite() const { return waterSprite_; }
  const sf::Sprite &getFlagSprite() const { return flagSprite_; }

  const sf::Texture &getBackgroundGrass () const { return grassBackgroundImage_; }
  const sf::Texture &getBackgroundSand () const { return sandBackgroundImage_; }

  AssetLoader(const AssetLoader &) = delete; // on interdit la copy
  AssetLoader& operator=(const AssetLoader&) = delete;

private:
  std::string assetsDir_;

  sf::Texture grassBackgroundImage_;
  sf::Texture sandBackgroundImage_;

  sf::Texture characterTexture_; // holds characterObjects.png
  sf::Texture tiledTexture_;     // holds tiledObjects.png
  sf::Texture staticTexture_;    // holds tiledObjects.png
  sf::Texture
      textTexture_; // holds tiledObjects.png
                    //  sf::IntRect
                    //  babaRect(constants::BABA_SPRITE_RECT_START.first,

  sf::Sprite babaSprite_;
  sf::Sprite wallSprite_;
  sf::Sprite lavaSprite_;
  sf::Sprite waterSprite_;
  sf::Sprite flagSprite_;

  // Charges les textures depuis le system fichier et les stock en memoire
  const bool loadTextures();

  const bool loadSingleTexture(const char *path, sf::Texture &textureToLoad);

  sf::IntRect rectFromStart(const std::pair<int, int> &start) const;
  void setupSprite(sf::Sprite &sprite, sf::Texture &texture,
                   const sf::IntRect &rect) const;
};
} // namespace ui
#endif // UI_ASSET_PARSER_HPP
