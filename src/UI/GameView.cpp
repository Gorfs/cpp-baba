#include "UI/GameView.hpp"
#include "../../include/Model/manager/GameManager.hpp"
#include "UI/SpriteRegistry.hpp"
#include <algorithm>

namespace ui {

GameView::GameView(sf::RenderWindow& window, ui::AssetLoader* assets)
  : window_(window), assets_(assets) {
}

void GameView::clear() { window_.clear(); }

void GameView::display() { window_.display(); }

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

bool compareZIndex(const model::Entity* a, const model::Entity* b) {
  const SpriteDefinition* defA = ui::findSpriteDefinition((a->getType()));
  const SpriteDefinition* defB = ui::findSpriteDefinition((b->getType()));
  return defA->zIndex < defB->zIndex;
}

void GameView::render(const model::GameManager& gameManager) {
  this->renderBackground(assets_->getBackgroundSand(), gameManager.getBoardSize());
  const std::vector<model::Entity*>& entities = gameManager.getAllEntities();
  // copy entities
  std::vector<model::Entity*> sortableEntities = entities;
  std::sort(sortableEntities.begin(), sortableEntities.end(), compareZIndex);
  for (const model::Entity* entity : sortableEntities) {
    drawEntity(entity);
  }

}

void GameView::drawEntity(const model::Entity* entity) {
  if (!entity) return;

  const model::Position& pos = entity->getBoardPosition();
  float pixel_x =
      static_cast<float>(pos.x() * constants::TILE_SIZE * constants::SCALE);
  float pixel_y =
      static_cast<float>(pos.y() * constants::TILE_SIZE * constants::SCALE);

  if (assets_) {
    // Assume EntityType maps directly to AssetType
    constants::EntityType assetType = (entity->getType());
    sf::Sprite sprite = assets_->getSprite(assetType);

    (sprite).setPosition(pixel_x + constants::TILE_SIZE / 2.f,
                         pixel_y + constants::TILE_SIZE / 2.f);
    window_.draw(sprite);

    return;
  } else {
    // test code : draw simple shapes if no assets provided
    sf::CircleShape shape(15.f);
    if (entity->hasProperty(constants::PropertyType::YOU))
      shape.setFillColor(sf::Color::Green);
    else if (entity->hasProperty(constants::PropertyType::STOP))
      shape.setFillColor(sf::Color::Red);
    else
      shape.setFillColor(sf::Color::White);

    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }
}

} // namespace ui