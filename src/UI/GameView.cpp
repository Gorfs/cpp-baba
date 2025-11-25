#include "UI/GameView.hpp"

namespace ui {

GameView::GameView(sf::RenderWindow& window, const ui::AssetLoader* assets)
    : window_(window), assets_(assets) {}

void GameView::clear() { window_.clear(); }

void GameView::display() { window_.display(); }

void GameView::renderBackground(const sf::Texture& backgroundTexture, const model::Board& board) {
  // set background to given texture at real size and repeat
  // get size of board not window
  sf::RectangleShape background(sf::Vector2f(board.getWidth() * constants::TILE_SIZE * constants::SCALE,
                                            board.getHeight()* constants::TILE_SIZE * constants::SCALE));

  // Enable texture repetition
  const_cast<sf::Texture&>(backgroundTexture).setRepeated(true);

  // if the texture is smaller, make it repeat
  // set rectangle to tile
  background.setTexture(&backgroundTexture);

  // Multiply dimensions by a factor to make the texture appear smaller and tile
  // more
  float scaleFactor = constants::SCALE;
  background.setTextureRect(sf::IntRect(0, 0, window_.getSize().x * scaleFactor,
                                        window_.getSize().y * scaleFactor));
  window_.draw(background);
}

void GameView::render(const model::Board& board) {
  // render le background
  this->renderBackground(assets_->getBackgroundSand(), board);
  const std::vector<model::Entity*>& entities = board.getEntityManager().getAllEntities();
  for (size_t i = 0; i < entities.size(); i++) {
    drawEntity(entities[i]);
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
    constants::EntityType assetType = static_cast<constants::EntityType>(entity->getType());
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

}  // namespace ui
