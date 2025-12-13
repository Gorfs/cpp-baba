#ifndef UI_ASSET_PARSER_HPP
#define UI_ASSET_PARSER_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <utility>
#include <vector>

#include "Utils/Constants.hpp"

namespace ui {

/**
 * @class AssetLoader
 * @brief Loads and manages game textures and sprite mappings.
 *
 * AssetLoader handles:
 * - Loading texture atlases from disk
 * - Extracting individual sprites from atlases
 * - Configuring sprite properties (origin, scale)
 * - Providing sprite lookup by EntityType
 *
 * ## Texture Organization:
 * - **characterObjects.png**: BABA and animated entities
 * - **tiledObjects.png**: Wall, floor tiles
 * - **staticObjects.png**: Props, decorations
 * - **textObjects.png**: All TEXT_* entities (TEXT_BABA, TEXT_IS, etc.)
 * - **objects.png**: Miscellaneous objects
 * - **backgrounds**: Grass, sand tiled backgrounds
 *
 * ## Sprite Registry:
 * - sprites_ vector indexed by EntityType enum
 * - Each sprite pre-configured with texture rect, scale, origin
 * - Fast O(1) lookup by entity type
 *
 * ## Initialization:
 * 1. Call loadAssets() once at startup
 * 2. Use getSprite() for rendering
 *
 * ## Memory:
 * - Owns texture objects (SFML manages GPU resources)
 * - Sprites store pointers to textures (must outlive sprites)
 *
 * ## Error Handling:
 * - Logs errors but continues loading (graceful degradation)
 * - Missing textures cause visual artifacts, not crashes
 *
 * @warning AssetLoader must outlive all sprites it provides.
 */
class AssetLoader {
 public:
  explicit AssetLoader(std::string assetsDir = "assets")
      : assetsDir_(std::move(assetsDir)) {}

  // load all Sprites
  bool loadAssets();

  // Get sprite by type, optionally specifying direction and animation frame
  sf::Sprite& getSprite(constants::EntityType type,
                        constants::Direction dir = constants::Direction::Down,
                        int animationFrame = 0);

  sf::Texture& getBackgroundGrass() { return grassBackgroundImage_; }
  sf::Texture& getBackgroundSand() { return sandBackgroundImage_; }

  AssetLoader(const AssetLoader&) = delete;  // on interdit la copy
  AssetLoader& operator=(const AssetLoader&) = delete;

 private:
  std::string assetsDir_;

  sf::Texture grassBackgroundImage_;
  sf::Texture sandBackgroundImage_;

  sf::Texture characterTexture_;  // holds characterObjects.png
  sf::Texture tiledTexture_;      // holds tiledObjects.png
  sf::Texture staticTexture_;     // holds staticObjects.png
  sf::Texture textTexture_;       // holds textObjects.png
  sf::Texture objectsTexture_;    // holds objects.png
                                  //

  // Outer vector indexed by EntityType, inner vector contains the sprites (directional/animated flattened)
  std::vector<std::vector<sf::Sprite>> sprites_;

  // Charges les textures depuis le system fichier et les stock en memoire
  const bool loadTextures();

  const bool loadSingleTexture(const char* path, sf::Texture& textureToLoad);

  sf::IntRect rectFromStart(const std::pair<int, int>& start) const;
  void setupSprite(sf::Sprite& sprite, sf::Texture& texture,
                   const sf::IntRect& rect) const;
};
}  // namespace ui
#endif  // UI_ASSET_PARSER_HPP
