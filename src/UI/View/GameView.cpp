#include "UI/View/GameView.hpp"
#include "UI/Assets/SpriteRegistry.hpp"
#include <algorithm>

namespace ui {

GameView::GameView(sf::RenderWindow &window, ui::AssetLoader *assets)
    : window_(window), assets_(assets) {}

void GameView::renderBackground(sf::Texture &backgroundTexture,
                                const std::pair<int, int> &boardSize,
                                float scale, const sf::Vector2f &offset) {
  sf::RectangleShape background(
      sf::Vector2f(boardSize.first * constants::TILE_SIZE * scale,
                   boardSize.second * constants::TILE_SIZE * scale));

  background.setPosition(offset);

  backgroundTexture.setRepeated(true);
  background.setTexture(&backgroundTexture);
  background.setTextureRect(
      sf::IntRect(0, 0, boardSize.first * constants::TILE_SIZE * scale,
                  boardSize.second * constants::TILE_SIZE * scale));
  window_.draw(background);
}

// Compare entities by zIndex for rendering order
bool compareZIndex(const model::EntityRenderInfo &a,
                   const model::EntityRenderInfo &b) {
  const SpriteDefinition *defA = ui::findSpriteDefinition(a.type);
  const SpriteDefinition *defB = ui::findSpriteDefinition(b.type);

  if (defA == nullptr && defB == nullptr) return false;

  return defA->zIndex < defB->zIndex;
}

void GameView::render(const model::GameRenderData &renderData) {
  // Calculate dynamic scale and offset
  float windowWidth = static_cast<float>(window_.getSize().x);
  float windowHeight = static_cast<float>(window_.getSize().y);

  float boardPixelWidth = renderData.boardWidth * constants::TILE_SIZE;
  float boardPixelHeight = renderData.boardHeight * constants::TILE_SIZE;

  if (boardPixelWidth == 0 || boardPixelHeight == 0)
    return;

  float scaleX = windowWidth / boardPixelWidth;
  float scaleY = windowHeight / boardPixelHeight;

  float scale = std::min(scaleX, scaleY);

  // Center the board
  float offsetX = (windowWidth - (boardPixelWidth * scale)) / 2.0f;
  float offsetY = (windowHeight - (boardPixelHeight * scale)) / 2.0f;
  sf::Vector2f offset(offsetX, offsetY);

  // Render background
  if (showBackground_) {
    this->renderBackground(assets_->getBackgroundSand(),
                           {renderData.boardWidth, renderData.boardHeight},
                           scale, offset);
  }

  // Sort entities by zIndex
  std::vector<model::EntityRenderInfo> sortableEntities = renderData.entities;
  std::sort(sortableEntities.begin(), sortableEntities.end(), compareZIndex);

  // Draw entities
  for (const model::EntityRenderInfo &entityInfo : sortableEntities) {
    drawEntity(entityInfo, scale, offset);
  }
}

void GameView::drawEntity(const model::EntityRenderInfo &entityInfo,
                          float scale, const sf::Vector2f &offset) {
  const model::Position &pos = entityInfo.position;
  float pixel_x =
      offset.x + static_cast<float>(pos.x() * constants::TILE_SIZE * scale);
  float pixel_y =
      offset.y + static_cast<float>(pos.y() * constants::TILE_SIZE * scale);

  if (assets_) {
    // Use a static counter to cycle animations
    // In a real game loop, this should be updated based on delta time
    static int frameCounter = 0;
    static sf::Clock animationClock;

    if (animationClock.getElapsedTime().asMilliseconds() >
        200) { // 200 ms par frame
      frameCounter++;
      animationClock.restart();
    }

    sf::Sprite sprite = assets_->getSprite(
        entityInfo.type, entityInfo.facingDirection, frameCounter);
    sprite.setScale(scale, scale);
    sprite.setPosition(pixel_x + (constants::TILE_SIZE * scale) / 2.f,
                       pixel_y + (constants::TILE_SIZE * scale) / 2.f);
    window_.draw(sprite);
  } else {
    // Fallback: draw simple shape if no assets
    sf::CircleShape shape(
        15.f * (scale / constants::SCALE)); // Adjust fallback shape size
    shape.setFillColor(sf::Color::White);
    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }
}

} // namespace ui
