#include "UI/GameView.hpp"
namespace ui {

GameView::GameView(sf::RenderWindow& window, const ui::AssetParser* assets)
    : window_(window), assets_(assets) {}

void GameView::clear() { window_.clear(); }

void GameView::display() { window_.display(); }

void GameView::render(const model::Board& board) {
  const std::vector<model::Entity*>& entities = board.getAllEntities();
  for (size_t i = 0; i < entities.size(); i++) {
    drawEntity(entities[i]);
  }
}

void GameView::drawEntity(const model::Entity* entity) {
  if (!entity) return;
  const model::Position& pos = entity->getBoardPosition();
  float pixel_x =
      static_cast<float>(pos.x() * config::TILE_SIZE * config::SCALE);
  float pixel_y =
      static_cast<float>(pos.y() * config::TILE_SIZE * config::SCALE);

  if (assets_) {
    sf::Sprite* spriteptr = nullptr;
    switch (entity->getType()) {
      case config::EntityType::BABA:
        *spriteptr = assets_->getBabaSprite();
        break;
      case config::EntityType::WALL:
        *spriteptr = assets_->getWallSprite();
        break;
      case config::EntityType::LAVA:
        *spriteptr = assets_->getLavaSprite();
        break;
      case config::EntityType::WATER:
        *spriteptr = assets_->getWaterSprite();
        break;
      case config::EntityType::FLAG:
        *spriteptr = assets_->getFlagSprite();
        break;
      default:
        break;
    }
    (*spriteptr)
        .setPosition(pixel_x + config::TILE_SIZE / 2.f,
                     pixel_y + config::TILE_SIZE / 2.f);
    window_.draw(*spriteptr);
    return;
  } else {
    // test code : draw simple shapes if no assets provided
    sf::CircleShape shape(15.f);
    if (entity->getComponent(config::PropertyType::YOU))
      shape.setFillColor(sf::Color::Green);
    else if (entity->getComponent(config::PropertyType::STOP))
      shape.setFillColor(sf::Color::Red);
    else
      shape.setFillColor(sf::Color::White);

    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }
}

}  // namespace ui
#include "UI/View/GameView.hpp"

namespace view {

GameView::GameView(sf::RenderWindow& window, const ui::AssetParser* assets)
    : window_(window), assets_(assets) {
  if (assets == nullptr) {
    throw std::runtime_error(
        "AssetParser pointer cannot be null");  // can't launch game without
                                                // loading sprites
  }
}

void GameView::clear() { window_.clear(); }

void GameView::display() { window_.display(); }

void GameView::render(const model::Board& board) {
  const std::vector<model::Entity*>& entities = board.getAllEntities();

  for (size_t i = 0; i < entities.size(); i++) {
    drawEntity(entities[i]);
  }
}

void GameView::drawEntity(const model::Entity* entity) {
  if (!entity) return;

  const model::Position& pos = entity->getBoardPosition();
  float pixel_x =
      static_cast<float>(pos.x() * config::TILE_SIZE * config::SCALE);
  float pixel_y =
      static_cast<float>(pos.y() * config::TILE_SIZE * config::SCALE);

  if (assets_) {
    sf::Sprite sprite;
    switch (entity->getType()) {
      case config::EntityType::BABA:
        sprite = assets_->getBabaSprite();
        break;
      case config::EntityType::WALL:
        sprite = assets_->getWallSprite();
        break;
      case config::EntityType::LAVA:
        sprite = assets_->getLavaSprite();
        break;
      case config::EntityType::WATER:
        sprite = assets_->getWaterSprite();
        break;
      case config::EntityType::FLAG:
        sprite = assets_->getFlagSprite();
        break;
      default:
        break;
    }
    sprite.setPosition(pixel_x + config::TILE_SIZE / 2.f,
                       pixel_y + config::TILE_SIZE / 2.f);
    window_.draw(sprite);
    return;
  }

  // Fallback: simple shapes if no assets provided
  sf::CircleShape shape(15.f);
  if (entity->getComponent(config::PropertyType::YOU))
    shape.setFillColor(sf::Color::Green);
  else if (entity->getComponent(config::PropertyType::STOP))
    shape.setFillColor(sf::Color::Red);
  else
    shape.setFillColor(sf::Color::White);

  shape.setPosition(pixel_x, pixel_y);
  window_.draw(shape);
}

}  // namespace view
