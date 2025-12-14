#include "UI/View/GameView.hpp"
#include "UI/Assets/SpriteRegistry.hpp"
#include <algorithm>

namespace ui {

GameView::GameView(sf::RenderWindow& window, ui::AssetLoader* assets)
  : window_(window), assets_(assets) {
}

void GameView::renderBackground(sf::Texture& backgroundTexture,
                                const std::pair<int, int>& boardSize) {
  sf::RectangleShape background(sf::Vector2f(
      boardSize.first * constants::TILE_SIZE * constants::SCALE,
      boardSize.second * constants::TILE_SIZE * constants::SCALE));

  backgroundTexture.setRepeated(true);
  background.setTexture(&backgroundTexture);
  float scaleFactor = constants::SCALE;
  background.setTextureRect(sf::IntRect(0, 0, window_.getSize().x * scaleFactor,
                                        window_.getSize().y * scaleFactor));
  window_.draw(background);
}

// Compare entities by zIndex for rendering order
bool compareZIndex(const model::EntityRenderInfo& a, const model::EntityRenderInfo& b) {
  const SpriteDefinition* defA = ui::findSpriteDefinition(a.type);
  const SpriteDefinition* defB = ui::findSpriteDefinition(b.type);
  return defA->zIndex < defB->zIndex;
}

void GameView::render(const model::GameRenderData& renderData) {
  // Render background
  this->renderBackground(assets_->getBackgroundSand(),
                        {renderData.boardWidth, renderData.boardHeight});

  // Sort entities by zIndex
  std::vector<model::EntityRenderInfo> sortableEntities = renderData.entities;
  std::sort(sortableEntities.begin(), sortableEntities.end(), compareZIndex);

  // Draw entities
  for (const model::EntityRenderInfo& entityInfo : sortableEntities) {
    drawEntity(entityInfo);
  }
}

void GameView::drawEntity(const model::EntityRenderInfo& entityInfo) {
  const model::Position& pos = entityInfo.position;
  float pixel_x =
      static_cast<float>(pos.x() * constants::TILE_SIZE * constants::SCALE);
  float pixel_y =
      static_cast<float>(pos.y() * constants::TILE_SIZE * constants::SCALE);

  if (assets_) {
    // Use a static counter to cycle animations
    // In a real game loop, this should be updated based on delta time
    static int frameCounter = 0;
    static sf::Clock animationClock;

    if (animationClock.getElapsedTime().asMilliseconds() > 200) { // 200 ms par frame
        frameCounter++;
        animationClock.restart();
    }

    sf::Sprite sprite = assets_->getSprite(entityInfo.type, entityInfo.facingDirection, frameCounter);
    sprite.setPosition(pixel_x + constants::TILE_SIZE / 2.f,
                       pixel_y + constants::TILE_SIZE / 2.f);
    window_.draw(sprite);
  } else {
    // Fallback: draw simple shape if no assets
    sf::CircleShape shape(15.f);
    shape.setFillColor(sf::Color::White);
    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }
}

} // namespace ui
