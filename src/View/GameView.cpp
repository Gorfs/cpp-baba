#include "View/GameView.hpp"
#include "Config/Constants.hpp"

namespace view
{

  GameView::GameView(sf::RenderWindow &window)
      : window_(window)
  {
  }

  void GameView::clear()
  {
    window_.clear();
  }

  void GameView::display()
  {
    window_.display();
  }

  void GameView::render(const model::Board &board, const model::Entity *player)
  {
    const std::vector<model::Entity *> &entities = board.getAllEntities();

    for (size_t i = 0; i < entities.size(); i++)
    {
      drawEntity(entities[i], entities[i] == player);
    }
  }

  void GameView::drawEntity(const model::Entity *entity, bool isPlayer)
  {
    if (!entity)
      return;

    const model::Position &pos = entity->getBoardPosition();
    float pixel_x = static_cast<float>(pos.x() * config::TILE_SIZE);
    float pixel_y = static_cast<float>(pos.y() * config::TILE_SIZE);

    sf::CircleShape shape(15.f);

    if (isPlayer)
    {
      shape.setFillColor(sf::Color::Green);
    }
    else
    {
      shape.setFillColor(sf::Color::Red);
    }

    shape.setPosition(pixel_x, pixel_y);
    window_.draw(shape);
  }

}
