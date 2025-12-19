#ifndef VIEW_GAMEVIEW_HPP
#define VIEW_GAMEVIEW_HPP

#include <SFML/Graphics.hpp>

#include "UI/Assets/AssetLoader.hpp"
#include "Model/GameRenderData.hpp"

namespace ui {

/**
 * @class GameView
 * @brief Renders active gameplay (entities, background).
 *
 * GameView is responsible for:
 * - Drawing tiled background texture
 * - Rendering all entities with correct sprites
 * - Sorting entities by z-index (layering)
 *
 * ## MVC Pattern:
 * - Pure View component (no game logic)
 * - Receives rendering data via DTO (GameRenderData)
 * - Decoupled from Model internals
 *
 * ## Rendering Pipeline:
 * 1. Draw repeated background texture
 * 2. Sort entities by zIndex (background to foreground)
 * 3. Draw each entity sprite at calculated pixel position
 *
 * ## Coordinate Mapping:
 * - Model: grid coordinates (e.g., x=5, y=3)
 * - View: pixel coordinates (e.g., 5 * TILE_SIZE * SCALE)
 *
 * ## Dependencies:
 * - Non-owning pointer to AssetLoader (for sprite lookup)
 * - Non-owning reference to sf::RenderWindow
 *
 * @warning AssetLoader must remain valid for GameView's lifetime.
 */
class GameView {
 public:
  /**
   * @brief Constructs GameView with window and asset loader.
   * @param window SFML window to draw to.
   * @param assets AssetLoader for sprite lookup (nullable).
   */
  GameView(sf::RenderWindow& window, ui::AssetLoader* assets = nullptr);

  // Rule of Three: Disable copying (contains references and non-owning pointers)
  GameView(const GameView&) = delete;
  GameView& operator=(const GameView&) = delete;

  /**
   * @brief Renders complete game scene.
   * @param renderData DTO containing entities and board info.
   *
   * Execution:
   * 1. Draw background
   * 2. Sort entities by zIndex
   * 3. Draw entities
   */
  void render(const model::GameRenderData& renderData);

  /**
   * @brief Draws repeated background texture.
   * @param backgroundTexture Texture to tile.
   * @param boardSize Board dimensions (for scaling).
   * @param scale Dynamic scale factor.
   * @param offset Offset to center the board.
   */
  void renderBackground(sf::Texture& backgroundTexture,
                        const std::pair<int, int>& boardSize, float scale, const sf::Vector2f& offset);

  /**
   * @brief Sets whether to show the background.
   * @param show True to show background, false to hide.
   */
  void setShowBackground(bool show) { showBackground_ = show; }

 private:
  sf::RenderWindow& window_;      ///< Non-owning reference to render target
  ui::AssetLoader* assets_{nullptr};  ///< Non-owning pointer to sprite provider
  bool showBackground_{true};     ///< Flag to control background visibility

  /**
   * @brief Draws a single entity sprite.
   * @param entityInfo Entity type and position.
   * @param scale Dynamic scale factor.
   * @param offset Offset to center the board.
   */
  void drawEntity(const model::EntityRenderInfo& entityInfo, float scale, const sf::Vector2f& offset);
};

}  // namespace ui

#endif
